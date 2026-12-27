// KnownDepth (known_depth.h) against a small depth buffer: whenever it says a mesh's depth is already there, drawing the
// mesh with a "greater or equal" test must leave the buffer as it was. Meshes are cut in pieces at random, as a flush does.
//   clang++ -std=c++20 -O2 ps2recomp/gpu/native/known_depth_test.cpp -o known_depth_test
//   known_depth_test [rounds] [seed]
#include "known_depth.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <random>

namespace
{
    constexpr uint32_t kSide = 24;
    struct Vertex { float x, y, z, rest[5]; };
    using Mesh = std::vector<Vertex>; // each "triangle" covers the pixel its first corner is in

    struct Buffer
    {
        float z[kSide * kSide] = {};
        bool draw(const Vertex *v, uint32_t count, const KnownDepth::Area &area, bool test)
        {
            bool changed = false;
            for (uint32_t i = 0; i < count; i += 3u)
            {
                const uint32_t x = uint32_t(v[i].x), y = uint32_t(v[i].y);
                if (x < area.x0 || x >= area.x1 || y < area.y0 || y >= area.y1)
                    continue;
                float &at = z[y * kSide + x];
                if (test && v[i].z < at)
                    continue;
                changed = changed || at != v[i].z;
                at = v[i].z;
            }
            return changed;
        }
    };
}

int main(int argc, char **argv)
{
    const uint32_t rounds = argc > 1 ? uint32_t(std::atoi(argv[1])) : 20000u;
    std::mt19937 random(argc > 2 ? uint32_t(std::atoi(argv[2])) : 1u);
    const auto below = [&](uint32_t n) { return uint32_t(random() % n); };
    uint64_t held = 0, asked = 0, wrong = 0, missedWhole = 0;
    for (uint32_t round = 0; round < rounds; ++round)
    {
        std::vector<Mesh> meshes(3);
        for (Mesh &m : meshes)
        {
            m.resize(3u * (1u + below(20)));
            for (Vertex &v : m)
                v = {float(below(kSide)), float(below(kSide)), float(below(1000)), {}};
        }
        if (below(2) != 0u) // one mesh the start of another
        {
            meshes[1] = meshes[0];
            meshes[1].resize(3u * (1u + below(uint32_t(meshes[0].size() / 3u))));
        }
        const KnownDepth::Area areas[2] = {{0, 0, kSide, kSide}, {4, 4, 16, 20}};
        Buffer buffer;
        KnownDepth known;
        bool whole[3][2] = {};
        for (uint32_t step = 0; step < 12u; ++step)
        {
            const uint32_t which = below(3), where = below(2);
            const Mesh &m = meshes[which];
            const bool test = below(8) != 0u;
            KnownDepth::Trail trail;
            uint32_t first = 0;
            bool all = true;
            while (first < m.size())
            {
                const uint32_t left = uint32_t(m.size()) - first, count = below(2) != 0u ? left : 3u * (1u + below(left / 3u));
                trail.add(&m[first], sizeof(Vertex), count);
                const bool there = test && known.holds(trail, areas[where]);
                asked += test ? 1u : 0u;
                held += there ? 1u : 0u;
                all = all && there;
                if (!test)
                {
                    known.forget();
                    std::fill(&whole[0][0], &whole[0][0] + 6, false);
                }
                const bool changed = buffer.draw(&m[first], count, areas[where], test);
                wrong += there && changed ? 1u : 0u;
                if (!there && test)
                    known.add(trail, areas[where]);
                first += count;
            }
            missedWhole += test && whole[which][where] && !all ? 1u : 0u;
            if (test)
                whole[which][where] = true;
        }
    }
    // Never cleared: it must not grow without end.
    KnownDepth menu;
    size_t most = 0;
    for (uint32_t i = 0; i < 100000u; ++i)
    {
        const Vertex v[3] = {{float(i), 0.0f, 1.0f, {}}, {1.0f, 0.0f, 1.0f, {}}, {0.0f, 1.0f, 1.0f, {}}};
        KnownDepth::Trail trail;
        trail.add(v, sizeof(Vertex), 3u);
        menu.add(trail, {0, 0, kSide, kSide});
        most = std::max(most, menu.size());
    }
    wrong += most > 1024u ? 1u : 0u;
    std::printf("asked=%llu held=%llu wrong=%llu drawn again and not recognized=%llu\n", (unsigned long long)asked, (unsigned long long)held, (unsigned long long)wrong, (unsigned long long)missedWhole);
    return wrong != 0u || held == 0u ? 1 : 0;
}
