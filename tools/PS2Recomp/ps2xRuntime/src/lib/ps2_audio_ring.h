#pragma once
// The SPU2's mix on its way to the host's audio device: a single-producer/single-consumer ring of 48 kHz stereo
// frames. The IOP writes in guest time, which runs close to real time but not evenly: while the game loads (a door, a
// new area) it comes in bursts, or stops for some tens of milliseconds. consume() follows the fill level with its read
// speed (up to +-1%), and what that cannot absorb it hides instead of cutting the waveform:
//  - too full (kHighFrames, so latency cannot build up): it leaves out a short piece, chosen where the sound before
//    and after it matches best, and crossfades over the joint. Dropping the new frames, as before, clicked;
//  - empty: the sound fades to silence, and playback fades in again once kPrimeFrames are there.
// Tested by ps2recomp/diagnostics/spu2_ring_test.cpp.
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

struct Spu2Ring
{
    static constexpr uint32_t kFrames = 16384u; // power of two
    static constexpr uint32_t kHighFrames = 6144u; // ~128 ms
    static constexpr uint32_t kPrimeFrames = 2048u; // ~43 ms
    static constexpr uint32_t kTargetFrames = 3072u; // ~64 ms
    static constexpr uint32_t kFadeFrames = 240u; // 5 ms
    static constexpr uint32_t kFadeMin = 64u; // shortest device request a crossfade fits in
    static constexpr uint32_t kSkipMin = 256u, kSkipMax = 1280u; // length of the piece left out

    std::array<int16_t, 2 * kFrames> data{};
    std::atomic<uint64_t> written{0}, read{0};
    // Consumer side only.
    bool primed = false;
    double fraction = 0.0; // position between the next two frames
    uint32_t fadeIn = 0u;  // frames of the fade-in still to play
    uint32_t fadeOut = 0u; // frames of the fade-out still to play
    std::array<double, 2> last{}; // last frame played, where the fade-out starts
    // Statistics (PS2X_SPU2_STATS=1): times it ran dry, frames of silence that caused, frames that found the ring
    // full, frames left out with a crossfade, lowest fill.
    std::atomic<uint32_t> dry{0}, silent{0}, dropped{0}, skipped{0}, lowest{UINT32_MAX};

    void produce(const int16_t *frames, uint32_t count)
    {
        const uint64_t w = written.load(std::memory_order_relaxed);
        if (w - read.load(std::memory_order_acquire) + count > kFrames)
        {
            dropped.fetch_add(count, std::memory_order_relaxed);
            return;
        }
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t at = static_cast<uint32_t>((w + i) & (kFrames - 1u)) * 2u;
            data[at] = frames[i * 2u];
            data[at + 1u] = frames[i * 2u + 1u];
        }
        written.store(w + count, std::memory_order_release);
    }

    void consume(int16_t *out, uint32_t count)
    {
        const uint64_t rd = read.load(std::memory_order_relaxed);
        const uint64_t available = written.load(std::memory_order_acquire) - rd;
        if (!primed && available >= kPrimeFrames)
        {
            primed = true;
            fadeIn = kFadeFrames;
            fadeOut = 0u;
        }
        if (!primed)
        {
            silence(out, 0u, count);
            return;
        }
        if (available < lowest.load(std::memory_order_relaxed))
            lowest.store(static_cast<uint32_t>(available), std::memory_order_relaxed);

        const double error = (static_cast<double>(available) - kTargetFrames) / kTargetFrames;
        const double step = 1.0 + std::clamp(error * 0.02, -0.01, 0.01);
        double pos = fraction;
        uint32_t i = 0;
        if (available > kHighFrames && count >= kFadeMin)
        {
            const uint32_t skip = bestSkip(rd), fade = std::min(count, kFadeFrames);
            for (; i < fade; ++i, pos += step)
            {
                const double in = (i + 0.5) / fade;
                emit(out, i, sample(rd, pos, 0u) * (1.0 - in) + sample(rd, pos + skip, 0u) * in,
                     sample(rd, pos, 1u) * (1.0 - in) + sample(rd, pos + skip, 1u) * in);
            }
            pos += skip;
            skipped.fetch_add(skip, std::memory_order_relaxed);
        }
        for (; i < count && static_cast<uint64_t>(pos) + 3u < available; ++i, pos += step)
            emit(out, i, sample(rd, pos, 0u), sample(rd, pos, 1u));
        const uint64_t consumed = static_cast<uint64_t>(pos);
        fraction = pos - static_cast<double>(consumed);
        read.store(rd + consumed, std::memory_order_release);
        if (i < count)
        {
            dry.fetch_add(1u, std::memory_order_relaxed);
            primed = false;
            // The fade covers the frames just written; what does not fit in them holds the last sample.
            fadeOut = kFadeFrames;
            for (uint32_t k = i - std::min(i, kFadeFrames); k < i; ++k)
            {
                const double gain = static_cast<double>(--fadeOut) / kFadeFrames;
                out[k * 2u] = static_cast<int16_t>(out[k * 2u] * gain);
                out[k * 2u + 1u] = static_cast<int16_t>(out[k * 2u + 1u] * gain);
            }
            silence(out, i, count);
        }
    }

private:
    [[nodiscard]] double frame(uint64_t index, uint32_t channel) const
    {
        return data[static_cast<uint32_t>(index & (kFrames - 1u)) * 2u + channel];
    }

    // Cubic (Catmull-Rom) interpolation over 4 frames: linear interpolation at a drifting fraction acts as a
    // low-pass filter (-9 dB at 18 kHz halfway between frames) and dulled sharp sounds such as gunshots.
    // The frame before the read position is kept in the ring (the read index lags one frame behind).
    [[nodiscard]] double sample(uint64_t rd, double pos, uint32_t ch) const
    {
        const uint64_t whole = static_cast<uint64_t>(pos);
        const double t = pos - static_cast<double>(whole);
        const double y0 = frame(rd + whole, ch), y1 = frame(rd + whole + 1u, ch);
        const double y2 = frame(rd + whole + 2u, ch), y3 = frame(rd + whole + 3u, ch);
        return y1 + 0.5 * t * (y2 - y0 + t * (2.0 * y0 - 5.0 * y1 + 4.0 * y2 - y3 + t * (3.0 * (y1 - y2) + y3 - y0)));
    }

    void emit(int16_t *out, uint32_t i, double left, double right)
    {
        const double gain = fadeIn != 0u ? 1.0 - static_cast<double>(fadeIn--) / kFadeFrames : 1.0;
        last = {std::clamp(left * gain, -32768.0, 32767.0), std::clamp(right * gain, -32768.0, 32767.0)};
        out[i * 2u] = static_cast<int16_t>(last[0]);
        out[i * 2u + 1u] = static_cast<int16_t>(last[1]);
    }

    void silence(int16_t *out, uint32_t i, uint32_t count)
    {
        silent.fetch_add(count - i, std::memory_order_relaxed);
        for (; i < count && fadeOut != 0u; ++i)
        {
            const double gain = static_cast<double>(--fadeOut) / kFadeFrames;
            out[i * 2u] = static_cast<int16_t>(last[0] * gain);
            out[i * 2u + 1u] = static_cast<int16_t>(last[1] * gain);
        }
        std::memset(out + i * 2u, 0, (count - i) * 2u * sizeof(int16_t));
    }

    // How many frames to leave out: where the sound after the piece is most like the sound the piece starts with.
    [[nodiscard]] uint32_t bestSkip(uint64_t rd) const
    {
        uint32_t best = kSkipMin;
        double bestDifference = 0.0;
        for (uint32_t skip = kSkipMin; skip <= kSkipMax; skip += 2u)
        {
            double difference = 0.0;
            for (uint32_t i = 0; i < kFadeFrames; i += 4u)
                for (uint32_t ch = 0; ch < 2u; ++ch)
                    difference += std::abs(frame(rd + 1u + i, ch) - frame(rd + 1u + i + skip, ch));
            if (skip == kSkipMin || difference < bestDifference)
            {
                best = skip;
                bestDifference = difference;
            }
        }
        return best;
    }
};
