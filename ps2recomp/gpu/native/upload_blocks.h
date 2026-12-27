// Whole blocks of a host transfer, from rows of pixels to where the GS keeps them, four vectors at a time.
//
// Silent Hill Origins fills more texture memory than the console has in many rooms, so it sends the same textures over each
// other every frame (~4 MB in the motel's pool area): a pixel at a time that took most of the renderer's thread.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace gsn::blocks
{
    using Halves = uint16_t __attribute__((vector_size(16)));
    using Pairs = uint64_t __attribute__((vector_size(16)));

    inline Halves load(const uint8_t *from)
    {
        Halves v;
        std::memcpy(&v, from, sizeof(v));
        return v;
    }

    // Leaves memory that already holds the value untouched. Returns whether anything differed.
    inline bool store(uint8_t *to, Pairs a, Pairs b, Pairs c, Pairs d)
    {
        Pairs held[4];
        std::memcpy(held, to, sizeof(held));
        const Pairs difference = (held[0] ^ a) | (held[1] ^ b) | (held[2] ^ c) | (held[3] ^ d);
        if ((difference[0] | difference[1]) == 0u)
            return false;
        const Pairs values[4] = {a, b, c, d};
        std::memcpy(to, values, sizeof(values));
        return true;
    }

    inline Pairs low(Pairs a, Pairs b) { return __builtin_shufflevector(a, b, 0, 2); }
    inline Pairs high(Pairs a, Pairs b) { return __builtin_shufflevector(a, b, 1, 3); }

    // 8x8 pixels of 32 bits.
    inline bool write32(uint8_t *block, const uint8_t *rows, size_t stride)
    {
        bool different = false;
        for (uint32_t column = 0; column < 4u; ++column, block += 64u, rows += 2u * stride)
        {
            const Pairs a0 = Pairs(load(rows)), a1 = Pairs(load(rows + 16u)), b0 = Pairs(load(rows + stride)), b1 = Pairs(load(rows + stride + 16u));
            different |= store(block, low(a0, b0), high(a0, b0), low(a1, b1), high(a1, b1));
        }
        return different;
    }

    // 16x8 pixels of 16 bits (PSMCT16 and PSMCT16S share the order inside a block).
    inline bool write16(uint8_t *block, const uint8_t *rows, size_t stride)
    {
        const auto left = [](Halves a, Halves b) { return Pairs(__builtin_shufflevector(a, b, 0, 8, 1, 9, 2, 10, 3, 11)); };
        const auto right = [](Halves a, Halves b) { return Pairs(__builtin_shufflevector(a, b, 4, 12, 5, 13, 6, 14, 7, 15)); };
        bool different = false;
        for (uint32_t column = 0; column < 4u; ++column, block += 64u, rows += 2u * stride)
        {
            const Halves a0 = load(rows), a1 = load(rows + 16u), b0 = load(rows + stride), b1 = load(rows + stride + 16u);
            const Pairs aLeft = left(a0, a1), bLeft = left(b0, b1), aRight = right(a0, a1), bRight = right(b0, b1);
            different |= store(block, low(aLeft, bLeft), high(aLeft, bLeft), low(aRight, bRight), high(aRight, bRight));
        }
        return different;
    }
}
