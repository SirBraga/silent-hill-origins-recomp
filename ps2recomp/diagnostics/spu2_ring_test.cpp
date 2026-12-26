// Tests the ring between the SPU2 and the host's audio device (ps2xRuntime/src/lib/ps2_audio_ring.h).
//   clang++ -std=c++20 -O2 -I tools/PS2Recomp/ps2xRuntime/src/lib ps2recomp/diagnostics/spu2_ring_test.cpp -o ring_test
//   ring_test                                 synthetic cases: steady, burst, stall
//   ring_test <ring log> <mix.raw> <out.raw>  replays a session (PS2X_SPU2_RING_LOG and PS2X_SPU2_WAV)
// "old" is the ring as it was: new frames dropped when full, silence without a fade when empty.
#include "ps2_audio_ring.h"

#include <cstdio>
#include <memory>
#include <vector>

namespace
{
    struct OldRing
    {
        Spu2Ring r; // storage and constants only
        double fraction = 0.0;
        void produce(const int16_t *frames, uint32_t count)
        {
            if (r.written - r.read + count > Spu2Ring::kHighFrames)
                r.dropped += count;
            else
                r.produce(frames, count);
        }
        void consume(int16_t *out, uint32_t count)
        {
            const uint64_t rd = r.read, available = r.written - rd;
            if (!r.primed && available >= Spu2Ring::kPrimeFrames)
                r.primed = true;
            uint32_t i = 0;
            double pos = fraction;
            const double error = (double(available) - Spu2Ring::kTargetFrames) / Spu2Ring::kTargetFrames;
            const double step = 1.0 + std::clamp(error * 0.02, -0.01, 0.01);
            auto at = [&](uint64_t index, uint32_t ch) { return double(r.data[((rd + index) & (Spu2Ring::kFrames - 1u)) * 2u + ch]); };
            for (; r.primed && i < count && uint64_t(pos) + 3u < available; ++i, pos += step)
                for (uint32_t ch = 0; ch < 2u; ++ch)
                {
                    const uint64_t w = uint64_t(pos);
                    const double t = pos - double(w), y0 = at(w, ch), y1 = at(w + 1, ch), y2 = at(w + 2, ch), y3 = at(w + 3, ch);
                    out[i * 2 + ch] = int16_t(std::clamp(y1 + 0.5 * t * (y2 - y0 + t * (2 * y0 - 5 * y1 + 4 * y2 - y3 + t * (3 * (y1 - y2) + y3 - y0))), -32768.0, 32767.0));
                }
            if (i < count)
            {
                r.dry += r.primed;
                r.silent += count - i;
                r.primed = false;
                std::memset(out + i * 2, 0, (count - i) * 4u);
            }
            fraction = pos - double(uint64_t(pos));
            r.read = rd + uint64_t(pos);
        }
        Spu2Ring &stats() { return r; }
    };
    struct NewRing
    {
        Spu2Ring r;
        void produce(const int16_t *frames, uint32_t count) { r.produce(frames, count); }
        void consume(int16_t *out, uint32_t count) { r.consume(out, count); }
        Spu2Ring &stats() { return r; }
    };

    struct Event { char side; uint32_t count; };
    struct Result { uint32_t dry, silent, dropped, skipped, clicks; double latency, highest; std::vector<int16_t> out; };

    // A click: a sample that a straight line through its neighbours misses by far more than it does around it.
    uint32_t countClicks(const std::vector<int16_t> &x)
    {
        uint32_t clicks = 0;
        std::vector<double> bend(x.size() / 2);
        for (size_t i = 1; i + 1 < bend.size(); ++i)
            for (size_t ch = 0; ch < 2; ++ch)
                bend[i] = std::max(bend[i], std::abs(double(x[(i - 1) * 2 + ch]) - 2.0 * x[i * 2 + ch] + x[(i + 1) * 2 + ch]));
        for (size_t i = 64, quiet = 0; i + 64 < bend.size(); ++i)
        {
            if (quiet) { --quiet; continue; }
            if (bend[i] < 150.0)
                continue;
            double around = 0.0;
            for (size_t k = 4; k < 64; ++k)
                around = std::max({around, bend[i - k], bend[i + k]});
            if (bend[i] > 4.0 * around)
                ++clicks, quiet = 64;
        }
        return clicks;
    }

    template <class Ring>
    Result run(const std::vector<Event> &events, const std::vector<int16_t> &mix)
    {
        auto ring = std::make_unique<Ring>();
        Result result{};
        size_t at = 0;
        uint64_t reads = 0;
        for (const Event &e : events)
        {
            if (e.side == 'P')
            {
                if ((at + e.count) * 2 > mix.size())
                    break;
                ring->produce(mix.data() + at * 2, e.count);
                at += e.count;
                continue;
            }
            const double fill = double(ring->stats().written - ring->stats().read);
            result.latency += fill;
            result.highest = std::max(result.highest, fill);
            ++reads;
            result.out.resize(result.out.size() + e.count * 2);
            ring->consume(result.out.data() + result.out.size() - e.count * 2, e.count);
        }
        const Spu2Ring &r = ring->stats();
        result.dry = r.dry, result.silent = r.silent, result.dropped = r.dropped, result.skipped = r.skipped;
        result.latency /= reads ? double(reads) * 48.0 : 1.0;
        result.highest /= 48.0;
        result.clicks = countClicks(result.out);
        return result;
    }

    bool g_failed = false;
    void expect(bool ok, const char *what)
    {
        if (!ok)
            std::printf("  FAILED: %s\n", what), g_failed = true;
    }

    void print(const char *name, const Result &r)
    {
        std::printf("  %s: dry=%u silent=%u dropped=%u skipped=%u clicks=%u latency mean=%.1f max=%.1f ms\n", name, r.dry, r.silent,
                    r.dropped, r.skipped, r.clicks, r.latency, r.highest);
    }

    void synthetic(const char *name, size_t burstAt, uint32_t burst, uint32_t stall, bool overflows, bool empties)
    {
        std::vector<int16_t> mix(48000 * 2 * 9);
        for (size_t i = 0; i < mix.size() / 2; ++i)
            mix[i * 2] = mix[i * 2 + 1] = int16_t(9000.0 * std::sin(double(i) * 0.0288) + 4000.0 * std::sin(double(i) * 0.0713));
        std::vector<Event> events;
        for (size_t tick = 0; tick < 800; ++tick)
        {
            const bool stalled = tick >= burstAt && tick < burstAt + stall;
            if (!stalled)
                events.push_back({'P', 480});
            for (uint32_t k = 0; tick == burstAt && k < burst; ++k)
                events.push_back({'P', 480});
            events.push_back({'C', 480});
        }
        std::printf("%s\n", name);
        const Result before = run<OldRing>(events, mix), after = run<NewRing>(events, mix);
        print("old", before);
        print("new", after);
        expect(after.clicks == 0u, "no clicks");
        expect(after.dropped == 0u, "nothing dropped");
        expect((after.skipped != 0u) == overflows, "skips only when too full");
        expect((after.dry != 0u) == empties, "runs dry only in the stall");
        expect(after.highest < 340.0, "latency bounded");
        if (overflows || empties)
            expect(before.clicks != 0u, "the old ring clicks here (the test sees it)");
    }
}

int main(int argc, char **argv)
{
    if (argc == 4)
    {
        std::vector<Event> events;
        std::vector<int16_t> mix;
        if (std::FILE *f = std::fopen(argv[1], "rb"))
        {
            Event e{};
            while (std::fscanf(f, " %c%u", &e.side, &e.count) == 2)
                events.push_back(e);
            std::fclose(f);
        }
        if (std::FILE *f = std::fopen(argv[2], "rb"))
        {
            std::fseek(f, 0, SEEK_END);
            mix.resize(size_t(std::ftell(f)) / 4 * 2);
            std::rewind(f);
            mix.resize(std::fread(mix.data(), 2, mix.size(), f) / 2 * 2);
            std::fclose(f);
        }
        print("old", run<OldRing>(events, mix));
        const Result after = run<NewRing>(events, mix);
        print("new", after);
        std::printf("  clicks already in the SPU2's own mix: %u\n", countClicks(mix));
        if (std::FILE *f = std::fopen(argv[3], "wb"))
        {
            std::fwrite(after.out.data(), 2, after.out.size(), f);
            std::fclose(f);
        }
        return 0;
    }
    synthetic("steady", 300, 0, 0, false, false);
    synthetic("burst of 100 ms", 300, 10, 0, true, false);
    synthetic("burst of 200 ms", 300, 20, 0, true, false);
    synthetic("stall of 120 ms", 300, 0, 12, false, true);
    std::printf(g_failed ? "FAILED\n" : "OK\n");
    return g_failed;
}
