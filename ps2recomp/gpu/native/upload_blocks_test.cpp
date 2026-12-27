// Random host transfers written a block at a time (upload_blocks.h) and a pixel at a time: VRAM, the blocks reported as
// changed and the blocks covered have to be the same.
//   clang++ -std=c++20 -O2 -march=x86-64-v2 -I ps2recomp/gpu/native -I tools/PS2Recomp/ps2xRuntime/include \
//     ps2recomp/gpu/native/upload_blocks_test.cpp tools/PS2Recomp/ps2xRuntime/src/lib/gs/ps2_gs_memory.cpp -o upload_blocks_test
//   upload_blocks_test [transfers] [seed]
#include "gs_decode.h"
#include <chrono>
#include <random>
#include <set>

namespace
{
    struct Recorder final : gsn::Sink
    {
        std::set<uint16_t> changed, covered;
        uint64_t hash = 0;
        void stateChanging() override {}
        void triangle(const gsn::Vertex &, const gsn::Vertex &, const gsn::Vertex &) override {}
        void sprite(const gsn::Vertex &, const gsn::Vertex &) override {}
        void line(const gsn::Vertex &, const gsn::Vertex &) override {}
        void point(const gsn::Vertex &) override {}
        void vramWritten(const std::vector<uint16_t> &blocks) override { changed.insert(blocks.begin(), blocks.end()); }
        void uploadFinished(uint32_t, bool, uint64_t h, uint64_t, std::vector<uint16_t> &blocks) override { covered.insert(blocks.begin(), blocks.end()); hash = h; }
        bool uploadUnchanged(uint32_t, bool, uint64_t, uint64_t) override { return false; }
    };

    struct Side
    {
        std::vector<uint8_t> vram = std::vector<uint8_t>(4u << 20);
        Recorder sink;
        gsn::Frontend frontend;
        explicit Side(bool whole)
        {
            frontend.vram = vram.data();
            frontend.sink = &sink;
            frontend.wholeBlocks = whole;
        }
        void send(uint64_t buffer, uint64_t position, uint64_t size, const std::vector<uint8_t> &data, size_t cut)
        {
            sink.changed.clear();
            sink.covered.clear();
            frontend.writeRegister(0x50, buffer);
            frontend.writeRegister(0x51, position);
            frontend.writeRegister(0x52, size);
            frontend.writeRegister(0x53, 0);
            frontend.transferData(data.data(), uint32_t(cut));
            frontend.transferData(data.data() + cut, uint32_t(data.size() - cut));
        }
    };
}

int main(int argc, char **argv)
{
    GSMem::InitLookupTables();
    const uint32_t transfers = argc > 1 ? uint32_t(std::atoi(argv[1])) : 60000u;
    std::mt19937 random(argc > 2 ? uint32_t(std::atoi(argv[2])) : 1u);
    const auto below = [&](uint32_t n) { return uint32_t(random() % n); };
    Side fast(true), slow(false);
    std::vector<uint8_t> data;
    uint32_t aligned = 0, unchanged = 0;
    for (uint32_t i = 0; i < transfers; ++i)
    {
        static const uint32_t formats[] = {0x00, 0x02, 0x0A, 0x30, 0x32, 0x3A, 0x01, 0x13, 0x14};
        const uint32_t psm = formats[below(8) != 0 ? below(6) : below(9)];
        const uint32_t bits = gsn::Swizzle::of(psm).bits, step = below(6) != 0 ? (bits == 32u ? 8u : 16u) : 1u, down = step == 1u ? 1u : 8u;
        const uint32_t bw = below(12), dbp = below(3) != 0 ? below(0x4000) & ~31u : below(0x4000);
        const uint32_t dx = below(3) != 0 ? 0u : below(256u / step) * step, dy = below(3) != 0 ? 0u : below(256u / down) * down;
        const uint32_t w = (1u + below(160u / step)) * step, h = (1u + below(160u / down)) * down;
        aligned += step != 1u;
        if (below(4) != 0 || data.size() != (size_t(w) * h * bits + 7u) / 8u)
        {
            data.resize((size_t(w) * h * bits + 7u) / 8u);
            // Few values, so that part of what is sent is already there.
            const uint32_t kinds = below(2) != 0 ? 2u : 256u;
            for (uint8_t &byte : data)
                byte = uint8_t(below(kinds));
        }
        const uint64_t buffer = (uint64_t(dbp) << 32) | (uint64_t(bw) << 48) | (uint64_t(psm) << 56), position = (uint64_t(dx) << 32) | (uint64_t(dy) << 48), size = w | (uint64_t(h) << 32);
        const size_t cut = below(3) != 0 ? 0u : below(uint32_t(data.size()) + 1u);
        for (uint32_t again = 0; again < 1u + (below(8) == 0u); ++again)
        {
            fast.send(buffer, position, size, data, cut);
            slow.send(buffer, position, size, data, data.size());
            unchanged += fast.sink.changed.empty();
            if (fast.sink.changed != slow.sink.changed || fast.sink.covered != slow.sink.covered || fast.sink.hash != slow.sink.hash
                || (i % 16u == 0u && fast.vram != slow.vram))
            {
                std::printf("transfer %u differs: psm %02x dbp %u bw %u at %u,%u size %ux%u\n", i, psm, dbp, bw, dx, dy, w, h);
                return 1;
            }
        }
    }
    if (fast.vram != slow.vram)
        return std::puts("VRAM differs"), 1;
    std::printf("%u transfers (%u in whole blocks, %u changing nothing): the same\n", transfers, aligned, unchanged);
    std::vector<uint8_t> a(128u * 64u * 2u), b(a.size(), 7u);
    for (uint8_t &byte : a)
        byte = uint8_t(random());
    for (Side *side : {&slow, &fast})
    {
        const auto start = std::chrono::steady_clock::now();
        for (uint32_t i = 0; i < 20000u; ++i)
            side->send((uint64_t((i * 64u) & 0x3FC0u) << 32) | (2ull << 48) | (2ull << 56), 0, 128u | (64ull << 32), (i >> 8) & 1u ? a : b, 0);
        std::printf("%s: %.2f GB/s\n", side == &fast ? "blocks" : "pixels", 20000.0 * double(a.size()) / std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count());
    }
    return 0;
}
