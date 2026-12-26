// Random GIF packets decoded with strips taken whole (strip_vertices.h) and one vertex at a time: the vertices, how far each
// batch reaches and the state left behind have to be the same.
//   clang++ -std=c++20 -O2 -march=x86-64-v2 -I ps2recomp/gpu/native -I tools/PS2Recomp/ps2xRuntime/include \
//     ps2recomp/gpu/native/strip_vertices_test.cpp tools/PS2Recomp/ps2xRuntime/src/lib/gs/ps2_gs_memory.cpp -o strip_vertices_test
//   strip_vertices_test [streams] [first seed]
#include "gs_decode.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>

namespace strip_test
{
    using Quad = std::array<uint32_t, 4>;

    // A stream of GIF packets, and where it is cut into transfers.
    struct Stream
    {
        std::vector<Quad> data;
        std::vector<uint32_t> cuts; // quadwords
    };

    struct Maker
    {
        std::mt19937 random;
        Stream stream;
        uint32_t below(uint32_t n) { return random() % n; }
        bool oneIn(uint32_t n) { return below(n) == 0u; }
        void quad(uint64_t lo, uint64_t hi) { stream.data.push_back({uint32_t(lo), uint32_t(lo >> 32), uint32_t(hi), uint32_t(hi >> 32)}); }
        void tag(uint32_t loops, uint32_t format, uint32_t registers, uint64_t list, int prim = -1)
        {
            quad(uint64_t(loops) | 0x8000u | (prim >= 0 ? (1ull << 46) | (uint64_t(prim) << 47) : 0ull) | (uint64_t(format) << 58) | (uint64_t(registers & 15u) << 60), list);
        }
        void set(uint32_t address, uint64_t value)
        {
            tag(1, 0, 1, 0xE);
            quad(value, address);
        }
        float coordinate() { return oneIn(40) ? -0.0f : float(int32_t(below(8192)) - 4096) / float(1u + below(700)); }
        uint32_t mostly(uint32_t value, uint32_t mask) { return oneIn(3) ? value | (random() & ~mask) : value; } // bits the GS ignores
        // ST, RGBAQ, XYZF2
        void vertex(uint32_t &x, uint32_t &y, uint32_t adcOneIn)
        {
            Quad st, colour, place;
            const float s = coordinate(), t = coordinate(), q = oneIn(9) ? 1.0f : std::fabs(coordinate()) + 0.001f;
            std::memcpy(&st[0], &s, 4);
            std::memcpy(&st[1], &t, 4);
            std::memcpy(&st[2], &q, 4);
            st[3] = random();
            for (uint32_t &c : colour)
                c = mostly(below(256), 0xFFu);
            x = oneIn(30) ? below(65536) : (x + below(900) - 450u) & 0xFFFFu;
            y = oneIn(30) ? below(65536) : (y + below(900) - 450u) & 0xFFFFu;
            place[0] = mostly(x, 0xFFFFu);
            place[1] = mostly(y, 0xFFFFu);
            place[2] = mostly((oneIn(20) ? 0xFFFFFFu : random() & 0xFFFFFFu) << 4, 0xFFFFFF0u);
            place[3] = mostly(below(256) << 4, 0x8FF0u) | (oneIn(adcOneIn) ? 0x8000u : 0u);
            stream.data.push_back(st);
            stream.data.push_back(colour);
            stream.data.push_back(place);
        }
        uint32_t prim()
        {
            static const uint32_t modes[] = {0x1Cu, 0x1Cu, 0x1Cu, 0x3Cu, 0x5Cu, 0x7Cu, 0x0Cu, 0x14u, 0x11Cu, 0x21Cu, 0x1Bu, 0x1Du, 0x16u, 0x1Au};
            return modes[below(uint32_t(std::size(modes)))];
        }
        void state()
        {
            switch (below(9))
            {
            case 0: set(0x18, uint64_t(27648u + below(64) * 8u) | (uint64_t(27648u + below(64) * 8u) << 32)); break; // XYOFFSET
            case 1: set(0x00, prim()); break;
            case 2: set(0x1B, prim() & 0x7F8u); break;
            case 3: set(0x1A, oneIn(3) ? 0u : 1u); break;
            case 4: set(0x01, (uint64_t(random()) << 32) | random()); break;
            case 5: set(0x03, random()); break;                                                         // UV
            case 6: set(0x42, oneIn(2) ? 0x44u : 0x48u); break;                                         // ALPHA
            case 7: set(0x47, 0x10000u | (uint64_t(oneIn(6) ? 0u : 1u + below(3)) << 17)); break;       // TEST
            default: set(0x06, 0x2000ull | (10ull << 14) | (uint64_t(4u + below(5)) << 26) | (uint64_t(4u + below(5)) << 30) | (1ull << 34)); break; // TEX0
            }
        }
        void fill(uint32_t packets, uint32_t longest)
        {
            uint32_t x = 32768, y = 32768;
            set(0x18, 27648u | (uint64_t(27648u) << 32));
            set(0x00, 0x1Cu);
            for (uint32_t i = 0; i < packets; ++i)
            {
                if (oneIn(3))
                    state();
                const uint32_t vertices = 1u + (oneIn(3) ? below(8) : below(longest)), adc = oneIn(4) ? 2u : oneIn(8) ? 1u : 12u;
                switch (below(12))
                {
                case 0: // the same registers with another one in between
                    tag(vertices, 0, 4, 0x4F12);
                    for (uint32_t v = 0; v < vertices; ++v)
                    {
                        vertex(x, y, adc);
                        const Quad place = stream.data.back();
                        stream.data.back() = {random(), random(), random(), random()};
                        stream.data.push_back(place);
                    }
                    break;
                case 1: // PRIM, a state register or XYZ2 between the vertices
                    tag(vertices, 0, 4, 0xE412);
                    for (uint32_t v = 0; v < vertices; ++v)
                    {
                        vertex(x, y, adc);
                        oneIn(3) ? quad(prim(), 0x00) : oneIn(2) ? quad(random(), 0x03) : quad(random() & 0xFFFFFFFFu, 0x05);
                    }
                    break;
                default:
                    tag(vertices, 0, 3, 0x412, oneIn(2) ? int(prim()) : -1);
                    for (uint32_t v = 0; v < vertices; ++v)
                        vertex(x, y, adc);
                    break;
                }
            }
            for (uint32_t at = 0, longestCut = oneIn(2) ? 40u : 2000u; at < stream.data.size();)
                stream.cuts.push_back(at = std::min<uint32_t>(uint32_t(stream.data.size()), at + 1u + below(longestCut)));
        }
    };

    inline Stream make(uint32_t seed, uint32_t packets, uint32_t longest)
    {
        Maker maker;
        maker.random.seed(seed);
        maker.fill(packets, longest);
        return std::move(maker.stream);
    }

    // The renderer's part of the work: batches, and a buffer that fills up.
    class Recorder final : public gsn::Sink
    {
    public:
        gsn::Frontend frontend;
        std::vector<float> made; // everything drawn, and each batch's end
        std::vector<float> chunk;
        uint32_t capacity, used = 0, triangles = 0, whole = 0;
        uint64_t refused = 0, stray = 0;

        explicit Recorder(uint32_t room, bool strips) : chunk(size_t(room) * 8u, -7.0f), capacity(room)
        {
            frontend.sink = this;
            frontend.strips = strips;
        }
        void stateChanging() override { close(); }
        void triangle(const gsn::Vertex &a, const gsn::Vertex &b, const gsn::Vertex &c) override
        {
            begin();
            if (used + 3u > capacity)
                empty();
            for (const gsn::Vertex *in : {&a, &b, &c})
            {
                const float x = float(in->x) * (1.0f / 16.0f) - place.offsetX, y = float(in->y) * (1.0f / 16.0f) - place.offsetY;
                place.maxX = std::max(place.maxX, x);
                place.maxY = std::max(place.maxY, y);
                float *const to = chunk.data() + size_t(used++) * 8u;
                const uint32_t rgba = gouraud ? in->rgba : c.rgba;
                to[0] = x - place.shift;
                to[1] = y - place.shift;
                to[2] = float(int32_t(in->z & 0xFFFFFFu)) * (1.0f / 16777216.0f);
                std::memcpy(to + 3, &rgba, 4);
                to[4] = fst ? float(in->u) : in->s;
                to[5] = fst ? float(in->v) : in->t;
                to[6] = fst ? 1.0f : in->q;
                to[7] = float(in->fog);
            }
            ++triangles;
        }
        bool strip(const uint8_t *vertices, uint32_t count) override
        {
#if defined(GS_STRIP_VERTICES)
            while (count != 0u && !gsn::stripDraws(vertices))
                vertices += gsn::kStripVertexBytes, --count;
            if (count == 0u)
                return true;
            begin();
            if (!gouraud || fst || used + 3u * count > capacity)
            {
                ++refused;
                return false;
            }
            const uint32_t added = gsn::stripTriangles(vertices, count, place, chunk.data() + size_t(used) * 8u);
            used += 3u * added;
            triangles += added;
            whole += added;
            return true;
#else
            (void)vertices, (void)count;
            return false;
#endif
        }
        void sprite(const gsn::Vertex &a, const gsn::Vertex &b) override { other(a), other(b); }
        void line(const gsn::Vertex &a, const gsn::Vertex &b) override { other(a), other(b); }
        void point(const gsn::Vertex &a) override { other(a); }
        void vramWritten(const std::vector<uint16_t> &) override {}
        void uploadFinished(uint32_t, bool, uint64_t, uint64_t, std::vector<uint16_t> &) override {}
        bool uploadUnchanged(uint32_t, bool, uint64_t, uint64_t) override { return false; }
        void close()
        {
            if (!open)
                return;
            empty();
            made.insert(made.end(), {place.maxX, place.maxY, float(triangles)});
            open = false;
        }

    private:
        bool open = false, gouraud = false, fst = false;
        gsn::StripPlace place{};

        void begin()
        {
            if (open)
                return;
            const uint32_t mode = frontend.regs.mode();
            const uint64_t offset = frontend.regs.ctx[(mode >> 9) & 1u].xyoffset;
            gouraud = (mode & 8u) != 0u;
            fst = (mode & 0x100u) != 0u;
            place = {float(offset & 0xFFFFu) / 16.0f, float((offset >> 32) & 0xFFFFu) / 16.0f, (offset & 8u) != 0u ? 0.5f : 0.0f, 0.0f, 0.0f};
            open = true;
        }
        void empty()
        {
            made.insert(made.end(), chunk.begin(), chunk.begin() + ptrdiff_t(size_t(used) * 8u));
            // Nothing may be written past the last vertex.
            for (size_t i = size_t(used) * 8u; i < std::min(chunk.size(), size_t(used + 3u) * 8u); ++i)
                stray += chunk[i] != -7.0f;
            std::fill(chunk.begin(), chunk.begin() + ptrdiff_t(size_t(used) * 8u), -7.0f);
            used = 0;
        }
        void other(const gsn::Vertex &v)
        {
            begin();
            made.insert(made.end(), {float(v.x), float(v.y), v.s, v.t, v.q, float(v.fog)});
        }
    };

    inline void play(const Stream &stream, gsn::Frontend &frontend)
    {
        uint32_t at = 0;
        for (const uint32_t cut : stream.cuts)
        {
            // Each transfer in memory of its own size: reading outside it is a mistake (-fsanitize=address sees it).
            const std::vector<Quad> transfer(stream.data.begin() + at, stream.data.begin() + cut);
            frontend.gif(1, reinterpret_cast<const uint8_t *>(transfer.data()), uint32_t(transfer.size() * 16u));
            at = cut;
        }
    }
    inline bool same(const std::vector<float> &a, const std::vector<float> &b) { return a.size() == b.size() && std::memcmp(a.data(), b.data(), a.size() * 4u) == 0; }
}

#if !defined(STRIP_TEST_NO_MAIN)
int main(int argc, char **argv)
{
    using namespace strip_test;
    const uint32_t streams = argc > 1 ? uint32_t(std::strtoul(argv[1], nullptr, 0)) : 4000u, first = argc > 2 ? uint32_t(std::strtoul(argv[2], nullptr, 0)) : 1u;
    uint64_t failures = 0, triangles = 0, whole = 0, refused = 0;
    for (uint32_t seed = first; seed < first + streams; ++seed)
    {
        const Stream stream = make(seed, 40, seed % 5u == 0u ? 400u : 60u);
        const uint32_t room = seed % 3u == 0u ? 150u + seed % 97u : 6000u;
        Recorder strips(room, true), single(room, false);
        play(stream, strips.frontend);
        play(stream, single.frontend);
        // What each left behind shows in the triangles of the vertices that follow, whatever the primitive.
        for (Recorder *recorder : {&strips, &single})
        {
            recorder->close();
            for (const uint32_t prim : {0x1Cu, 0x11Cu})
            {
                recorder->frontend.regs.prim = prim; // without the restart of a PRIM write
                recorder->frontend.writeRegister(0x05, 0x1234567812345678ull);
                recorder->close();
            }
        }
        const bool good = same(strips.made, single.made) && strips.triangles == single.triangles && strips.stray == 0u;
        if (!good && failures++ < 10u)
            std::printf("FAIL seed %u: %zu against %zu values\n", seed, strips.made.size(), single.made.size());
        triangles += single.triangles;
        whole += strips.whole;
        refused += strips.refused;
    }
    std::printf("%u streams, %llu triangles, %llu of them in whole strips, %llu strips refused, %llu failures\n", streams, (unsigned long long)triangles, (unsigned long long)whole, (unsigned long long)refused,
                (unsigned long long)failures);
    return failures != 0u;
}
#endif
