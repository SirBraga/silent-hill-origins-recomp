#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

// Meshes a depth buffer already holds. A game that lights a room in several passes draws the same triangles again and
// again; from the second time on, writing their depth changes nothing, and an alpha test that only decides whether the
// depth is written decides nothing either (one draw instead of two, with the early depth test).
//
// Holds while the depth only grows: a draw that may lower it (a clear, a copy) must call forget().
//
// The renderer may hand a mesh over in pieces, cut at any triangle and not at the same one each time. So a mesh is kept
// as the hash of everything up to each of its triangles, and a piece carries on from the hash of the piece before it.
class KnownDepth
{
public:
    struct Area
    {
        uint32_t x0, y0, x1, y1;
        bool operator==(const Area &o) const { return x0 == o.x0 && y0 == o.y0 && x1 == o.x1 && y1 == o.y1; }
    };

    // The triangles drawn so far with one state, piece after piece.
    struct Trail
    {
        uint64_t a = 0x9E3779B97F4A7C15ull, b = 0xC2B2AE3D27D4EB4Full;
        size_t before = 0;            // triangles in the pieces before the last
        uint64_t hashBefore = 0;      // the hash up to there
        std::vector<uint64_t> hashes; // of the last piece: up to each of its triangles

        // Adds a piece: `count` vertices with their position (three floats) at the start of each.
        void add(const void *vertices, size_t stride, uint32_t count)
        {
            before += hashes.size();
            if (!hashes.empty())
                hashBefore = hashes.back();
            hashes.clear();
            const uint8_t *at = static_cast<const uint8_t *>(vertices);
            for (uint32_t i = 0; i + 3u <= count; i += 3u)
            {
                for (uint32_t corner = 0; corner < 3u; ++corner, at += stride)
                {
                    uint64_t xy;
                    uint32_t z;
                    std::memcpy(&xy, at, 8);
                    std::memcpy(&z, at + 8, 4);
                    a = (a ^ xy) * 0x9FB21C651E98DF25ull;
                    a ^= a >> 32;
                    b = (b ^ z) * 0xD6E8FEB86659FD93ull + a;
                    b ^= b >> 29;
                }
                hashes.push_back(a ^ (b * 0xFF51AFD7ED558CCDull));
            }
        }
        void restart()
        {
            hashes.clear();
            *this = Trail{0x9E3779B97F4A7C15ull, 0xC2B2AE3D27D4EB4Full, 0, 0, std::move(hashes)};
        }
    };

    // Whether the depth of the trail's last piece is already there.
    bool holds(const Trail &trail, const Area &area) const
    {
        if (trail.hashes.empty())
            return false;
        const size_t last = trail.before + trail.hashes.size() - 1u;
        for (const Mesh &m : meshes)
            if (m.area == area && last < m.hashes.size() && m.hashes[last] == trail.hashes.back())
                return true;
        return false;
    }

    // The trail's last piece has written its depth, every pixel of it.
    void add(const Trail &trail, const Area &area)
    {
        // A screen that never clears its depth (a menu) would add meshes for ever: start over now and then.
        held += trail.hashes.size();
        if (held > kMostTriangles || meshes.size() >= kMostMeshes)
        {
            forget();
            return;
        }
        if (trail.before == 0u)
        {
            meshes.push_back({area, trail.hashes});
            return;
        }
        for (Mesh &m : meshes)
            if (m.area == area && m.hashes.size() == trail.before && m.hashes.back() == trail.hashBefore)
            {
                m.hashes.insert(m.hashes.end(), trail.hashes.begin(), trail.hashes.end());
                return;
            }
    }

    void forget()
    {
        meshes.clear();
        held = 0;
    }
    size_t size() const { return meshes.size(); }

private:
    static constexpr size_t kMostMeshes = 1024u, kMostTriangles = 512u * 1024u;
    size_t held = 0; // triangles
    struct Mesh
    {
        Area area;
        std::vector<uint64_t> hashes;
    };
    std::vector<Mesh> meshes;
};
