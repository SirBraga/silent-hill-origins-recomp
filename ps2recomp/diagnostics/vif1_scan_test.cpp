// Vif1ChainScan against scanVif1(): made-up VIF1 streams, cut into pieces anywhere, with commands and their data across the cuts and across the end.
//   clang++ -std=gnu++20 -O2 -I tools/PS2Recomp/ps2xRuntime/src/lib ps2recomp/diagnostics/vif1_scan_test.cpp -o vif1_scan_test && vif1_scan_test [chains] [seed]
#include "ps2_vif1_scan.h"

#include <cstdio>
#include <cstdlib>
#include <vector>
#ifdef VIF1_SCAN_REFERENCE // another walk to compare with too
#include VIF1_SCAN_REFERENCE
#endif

int main(int argc, char **argv)
{
    const long chains = argc > 1 ? std::atol(argv[1]) : 200000;
    uint64_t z = 88172645463325252ull ^ (argc > 2 ? std::strtoull(argv[2], nullptr, 10) * 0x9E3779B97F4A7C15ull : 0ull);
    const auto rnd = [&z](uint32_t below) { z ^= z << 13; z ^= z >> 7; z ^= z << 17; return uint32_t((z >> 20) % below); };
    Vif1Shadow whole, pieces;
#ifdef VIF1_SCAN_REFERENCE
    Vif1Shadow reference;
#endif
    Vif1ChainScan scan;
    unsigned long long mismatches = 0, commands = 0, straddled = 0, cutAtEnd = 0, refused = 0, bytes = 0;
    for (long chain = 0; chain < chains; ++chain)
    {
        std::vector<uint8_t> data(rnd(8) == 0 ? rnd(40) : 0); // sometimes it starts with whatever
        for (uint8_t &b : data) b = uint8_t(rnd(256));
        const auto word = [&](uint32_t w) { const size_t at = data.size(); data.resize(at + 4); std::memcpy(data.data() + at, &w, 4); };
        std::vector<size_t> starts;
        uint32_t cycle = 0x0101u;
        for (uint32_t n = rnd(40) + (rnd(20) == 0 ? 400 : 0); n != 0; --n, ++commands)
        {
            starts.push_back(data.size());
            const uint32_t num = rnd(4) == 0 ? rnd(256) : rnd(6), kind = rnd(20);
            size_t follows = 0;
            if (kind < 3) { cycle = rnd(3) == 0 ? rnd(0x10000) : 0x0100u * rnd(5) + rnd(5); word(0x01000000u | cycle | (rnd(9) == 0 ? 0x80000000u : 0u)); }
            else if (kind < 6) word(0x06000000u | (rnd(2) != 0 ? 0x8000u : 0u) | (rnd(4) == 0 ? rnd(0x8000) : 0u));
            else if (kind == 6) { word(0x20000000u); follows = 4; }
            else if (kind == 7) { word(0x30000000u + 0x01000000u * rnd(2)); follows = 16; }
            else if (kind == 8) { word(0x4A000000u | num << 16); follows = (num == 0 ? 256u : num) * 8u; }
            else if (kind < 12) { const uint32_t qw = rnd(600) == 0 ? 0 : rnd(30) == 0 ? rnd(3000) : 1 + rnd(12); word(0x50000000u + 0x01000000u * rnd(2) + qw); follows = size_t(qw == 0 ? 65536u : qw) * 16u; }
            else if (kind < 18) { const uint32_t opcode = 0x60u + rnd(32); word(opcode << 24 | num << 16 | rnd(0x400)); follows = vif1UnpackBytes(uint8_t(opcode), uint8_t(num), cycle); }
            else if (kind == 18) word(uint32_t(rnd(0x10000)) << 16 | rnd(0x10000)); // any word at all: the walks lose the thread together
            else word(rnd(2) != 0 ? 0u : 0x11000000u); // NOP, FLUSH
            const size_t at = data.size();
            data.resize(at + follows);
            for (size_t i = at; i < data.size() && i < at + 64u; ++i) data[i] = uint8_t(rnd(256));
        }
        if (rnd(2) != 0) data.resize(data.size() - rnd(uint32_t(std::min<size_t>(data.size(), rnd(3) == 0 ? 40000 : 40)) + 1u)); // the end cuts a command
        if (rnd(3) != 0) data.resize((data.size() + 7u) & ~size_t(7));

        pieces = whole; // each chain goes on from what the last one left, packets behind the mask besides
        whole.fifoPacketsShadow = pieces.fifoPacketsShadow = rnd(4);
        if (rnd(6) == 0) whole.pendingDirectQw = pieces.pendingDirectQw = rnd(2) != 0 ? rnd(4) : rnd(3000);
        if (whole.pendingDirectQw > 5000u && rnd(3) != 0) whole.pendingDirectQw = pieces.pendingDirectQw = 0;
        const Vif1Shadow before = whole;
        scan.begin(pieces);
        const uint32_t step = rnd(5) == 0 ? 1u + rnd(24) : 1u + rnd(1u << (3u + rnd(12)));
        std::vector<uint8_t> copy; // grows, and moves, like the chain in the game
        size_t start = 0;
        for (size_t have = 0, cuts = 0; have < data.size(); ++cuts)
        {
            const size_t until = cuts > 400u ? data.size() : std::min(data.size(), have + (rnd(3) == 0 ? 8u * (1u + rnd(3)) : 1u + rnd(step)));
            copy.insert(copy.end(), data.begin() + std::ptrdiff_t(have), data.begin() + std::ptrdiff_t(until));
            have = until;
            scan.follow(copy.data(), copy.size());
            while (start < starts.size() && starts[start] + 4u <= have) ++start;
            straddled += start < starts.size() && starts[start] < have;
        }
        // The packets behind the mask may change between the start and the end; the rest may not, or it starts over.
        if (rnd(4) == 0) whole.fifoPacketsShadow = pieces.fifoPacketsShadow = rnd(4);
        if (rnd(50) == 0)
        {
            Vif1Shadow other = pieces;
            switch (rnd(3)) { case 0: other.maskShadow = !other.maskShadow; break; case 1: ++other.cycleShadow; break; default: ++other.pendingDirectQw; }
            const Vif1Shadow same = other;
            const bool done = scan.finish(other, data.size());
            mismatches += done || std::memcmp(&same.cycleShadow, &other.cycleShadow, 12) != 0 || same.maskShadow != other.maskShadow;
            ++refused;
        }
        if (!scan.finish(pieces, data.size())) ++mismatches;
#ifdef VIF1_SCAN_REFERENCE
        reference = before;
        reference.fifoPacketsShadow = whole.fifoPacketsShadow;
        referenceScan(reference, data.data(), uint32_t(data.size()));
#endif
        scanVif1(whole, data.data(), uint32_t(data.size()));
        cutAtEnd += whole.pendingDirectQw != 0u && whole.pendingDirectQw != before.pendingDirectQw;
        bytes += data.size();
        const auto same = [&](const Vif1Shadow &s) { return s.maskShadow == whole.maskShadow && s.cycleShadow == whole.cycleShadow && s.pendingDirectQw == whole.pendingDirectQw && s.fifoPacketsShadow == whole.fifoPacketsShadow; };
        if (!same(pieces)
#ifdef VIF1_SCAN_REFERENCE
            || !same(reference)
#endif
        )
            if (++mismatches <= 5u)
                std::printf("chain %ld: %zu bytes, mask %d/%d cycle %04x/%04x direct %u/%u packets %u/%u\n", chain, data.size(), pieces.maskShadow, whole.maskShadow, pieces.cycleShadow, whole.cycleShadow,
                            pieces.pendingDirectQw, whole.pendingDirectQw, pieces.fifoPacketsShadow, whole.fifoPacketsShadow);
    }
    std::printf("verified=%ld mismatches=%llu: %llu commands, %.1f MB, %llu VIFcodes across a cut, %llu chains that end inside a DIRECT, %llu refused starts\n", chains, mismatches, commands, double(bytes) / 1048576.0, straddled, cutAtEnd, refused);
    return mismatches != 0u;
}
