#pragma once
// Triangle strips turned into the vertices the GPU draws straight from their PACKED packet, instead of one register at
// a time. Test: strip_vertices_test.cpp. Without SSE4.1 there is no stripTriangles() and every vertex goes one by one.
#include <cstdint>
#if defined(__SSE4_1__)
#include <smmintrin.h>
#define GS_STRIP_VERTICES 1
#endif

namespace gsn
{
    constexpr uint32_t kStripVertexBytes = 48u; // ST, RGBAQ, XYZF2

    // The vertex closes a triangle (its ADC bit is off).
    inline bool stripDraws(const uint8_t *vertex) { return (vertex[45] & 0x80u) == 0u; }

    // Where the triangles land (see Batch), and how far right and down they reach so far.
    struct StripPlace
    {
        float offsetX, offsetY, shift;
        float maxX, maxY;
    };

#if defined(GS_STRIP_VERTICES)
    // `count` vertices of a strip, with the two before them right before in memory. For each triangle, three vertices of
    // x, y, z, rgba, s, t, q, fog go to `out`, which is written in order and never read: it may be write-combined memory.
    // Returns the number of triangles.
    inline uint32_t stripTriangles(const uint8_t *vertices, uint32_t count, StripPlace &place, float *out)
    {
        struct Made { __m128 place, texture, reach; };
        const __m128i fields = _mm_setr_epi32(0xFFFF, 0xFFFF, 0xFFFFFF, 0xFF), byte = _mm_set1_epi32(0xFF);
        const __m128 unit = _mm_setr_ps(1.0f / 16.0f, 1.0f / 16.0f, 1.0f / 16777216.0f, 1.0f);
        const __m128 offset = _mm_setr_ps(place.offsetX, place.offsetY, 0.0f, 0.0f), shift = _mm_setr_ps(place.shift, place.shift, 0.0f, 0.0f);
        const auto make = [&](const uint8_t *from) {
            const __m128i colour = _mm_and_si128(_mm_loadu_si128(reinterpret_cast<const __m128i *>(from + 16)), byte);
            const __m128i xyzf = _mm_loadu_si128(reinterpret_cast<const __m128i *>(from + 32));
            // Z and F sit four bits up in their words.
            const __m128 value = _mm_cvtepi32_ps(_mm_and_si128(_mm_blend_epi16(xyzf, _mm_srli_epi32(xyzf, 4), 0xF0), fields));
            const __m128i words = _mm_packs_epi32(colour, colour);
            Made made;
            made.reach = _mm_sub_ps(_mm_mul_ps(value, unit), offset);
            made.place = _mm_insert_ps(_mm_sub_ps(made.reach, shift), _mm_castsi128_ps(_mm_packus_epi16(words, words)), 0x30);
            made.texture = _mm_blend_ps(_mm_loadu_ps(reinterpret_cast<const float *>(from)), value, 8);
            return made;
        };
        const auto put = [&out](const Made &made) {
            _mm_storeu_ps(out, made.place);
            _mm_storeu_ps(out + 4, made.texture);
            out += 8;
        };
        Made a = make(vertices - 2u * kStripVertexBytes), b = make(vertices - kStripVertexBytes);
        __m128 reach = _mm_setr_ps(place.maxX, place.maxY, 0.0f, 0.0f);
        uint32_t triangles = 0;
        for (uint32_t i = 0; i < count; ++i, vertices += kStripVertexBytes)
        {
            const Made c = make(vertices);
            if (stripDraws(vertices))
            {
                put(a);
                put(b);
                put(c);
                reach = _mm_max_ps(reach, _mm_max_ps(a.reach, _mm_max_ps(b.reach, c.reach)));
                ++triangles;
            }
            a = b;
            b = c;
        }
        place.maxX = _mm_cvtss_f32(reach);
        place.maxY = _mm_cvtss_f32(_mm_shuffle_ps(reach, reach, 1));
        return triangles;
    }
#endif
}
