#pragma once
// What the EE side has to know of a VIF1 command stream that another thread consumes: the PATH3 mask, which the game polls, and
// what decides where the commands end. Test: ps2recomp/diagnostics/vif1_scan_test.cpp.
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

struct Vif1Shadow
{
    bool maskShadow = false;
    uint32_t cycleShadow = 0u;
    uint32_t pendingDirectQw = 0u;
    uint32_t fifoPacketsShadow = 0u; // PATH3 packets held behind the mask (GIF_STAT.FQC)
};

// Bytes of data after the VIFcode of an UNPACK.
inline uint32_t vif1UnpackBytes(uint8_t opcode, uint8_t num, uint32_t cycle)
{
    const uint32_t vn = (opcode >> 2) & 0x3u;
    const uint32_t vl = opcode & 0x3u;
    const uint32_t bitsPerComponent = vl == 0u ? 32u : (vl == 1u ? 16u : (vl == 2u ? 8u : (vn == 3u ? 4u : 16u)));
    const uint32_t bitsPerVector = (vl == 3u && vn == 3u) ? 16u : (vn + 1u) * bitsPerComponent;
    const uint32_t bytesPerVector = (bitsPerVector + 7u) / 8u;
    const uint32_t writeVectorCount = num == 0u ? 256u : static_cast<uint32_t>(num);
    uint32_t cl = cycle & 0xFFu;
    uint32_t wl = (cycle >> 8) & 0xFFu;
    if (cl == 0u)
        cl = 1u;
    if (wl == 0u)
        wl = 256u;
    uint32_t sourceVectorCount = writeVectorCount;
    if (cl < wl)
    {
        const uint32_t fullBlocks = writeVectorCount / wl;
        const uint32_t remainder = std::min(writeVectorCount % wl, cl);
        sourceVectorCount = fullBlocks * cl + remainder;
    }
    return (sourceVectorCount * bytesPerVector + 3u) & ~3u;
}

// Walks a VIF1 command stream the way processVIF1DataPrefix() consumes it,
// tracking only what decides command lengths and the PATH3 mask.
inline void scanVif1(Vif1Shadow &sink, const uint8_t *data, uint32_t sizeBytes)
{
    uint32_t pos = 0u;
    // The chain (3.7 MB a frame in the exam room) is mostly out of the cache by now, and each command's position
    // depends on the one before: fetching ahead took the walk from 2.3 to 0.9 million cycles there.
    constexpr uint32_t kPrefetchBytes = 2048u;
    uint32_t fetched = 0u;
    while (pos + 4u <= sizeBytes)
    {
        if (sink.pendingDirectQw != 0u)
        {
            const uint32_t availableQw = (sizeBytes - pos) / 16u;
            if (availableQw == 0u)
                break;
            const uint32_t chunkQw = std::min(sink.pendingDirectQw, availableQw);
            pos += chunkQw * 16u;
            sink.pendingDirectQw -= chunkQw;
            continue;
        }
        for (; fetched < sizeBytes && fetched < pos + kPrefetchBytes; fetched += 64u)
            __builtin_prefetch(data + fetched);
        uint32_t cmd;
        std::memcpy(&cmd, data + pos, 4);
        pos += 4u;
        const uint8_t opcode = (cmd >> 24) & 0x7Fu;
        const uint16_t imm = cmd & 0xFFFFu;
        const uint8_t num = (cmd >> 16) & 0xFFu;
        if (opcode == 0x01u) // STCYCL
            sink.cycleShadow = imm;
        else if (opcode == 0x06u) // MSKPATH3
        {
            const bool wasMasked = sink.maskShadow;
            sink.maskShadow = (imm & 0x8000u) != 0u;
            if (wasMasked && !sink.maskShadow && sink.fifoPacketsShadow != 0u)
                --sink.fifoPacketsShadow; // each unmask releases one packet
        }
        else if (opcode == 0x20u) // STMASK
        {
            if (pos + 4u > sizeBytes)
                break;
            pos += 4u;
        }
        else if (opcode == 0x30u || opcode == 0x31u) // STROW / STCOL
        {
            if (pos + 16u > sizeBytes)
                break;
            pos += 16u;
        }
        else if (opcode == 0x4Au) // MPG
        {
            pos += (num == 0u ? 256u : static_cast<uint32_t>(num)) * 8u;
            if (pos > sizeBytes)
                break;
        }
        else if (opcode == 0x50u || opcode == 0x51u) // DIRECT / DIRECTHL
        {
            const uint32_t requestedQw = imm == 0u ? 65536u : imm;
            const uint32_t availableQw = (sizeBytes - pos) / 16u;
            if (requestedQw > availableQw)
            {
                sink.pendingDirectQw = requestedQw - availableQw;
                break;
            }
            pos += requestedQw * 16u;
        }
        else if ((opcode & 0x60u) == 0x60u) // UNPACK
        {
            pos += vif1UnpackBytes(opcode, num, sink.cycleShadow);
            if (pos > sizeBytes)
                break;
        }
    }
}

// The same walk, a piece at a time while the chain is copied together, when what it reads is still in the cache. It takes the
// shadows as they are at the start and only changes them at the end, in finish().
class Vif1ChainScan
{
public:
    static constexpr uint32_t kPiece = 8192u; // bytes to copy between two calls of follow()

    void begin(const Vif1Shadow &shadow)
    {
        from = shadow;
        mask = shadow.maskShadow;
        cycle = shadow.cycleShadow;
        releases = 0u;
        next = directEnd = uint64_t(shadow.pendingDirectQw) * 16u;
    }

    // `have` bytes of the chain are there. A command goes to where the next one starts, there already or not.
    void follow(const uint8_t *data, size_t have)
    {
        // Bytes in a vector of UNPACK, by VN and VL.
        static constexpr uint8_t kVectorBytes[16] = {4, 2, 1, 2, 8, 4, 2, 4, 12, 6, 3, 6, 16, 8, 4, 2};
        uint64_t at = next;
        uint32_t now = cycle;
        while (at + 4u <= have)
        {
            uint32_t cmd;
            std::memcpy(&cmd, data + at, 4);
            at += 4u;
            const uint32_t opcode = (cmd >> 24) & 0x7Fu, num = (cmd >> 16) & 0xFFu, imm = cmd & 0xFFFFu;
            if (opcode < 0x20u) // no data; a third of all commands are NOP
            {
                if (opcode == 0x01u) // STCYCL
                    now = imm;
                else if (opcode == 0x06u) // MSKPATH3
                {
                    const bool wasMasked = mask;
                    mask = (imm & 0x8000u) != 0u;
                    releases += wasMasked && !mask;
                }
            }
            else if (opcode >= 0x60u) // UNPACK
            {
                const uint32_t cl = now & 0xFFu, wl = now >> 8;
                if (num != 0u && wl != 0u && cl >= wl) // a vector for each one written
                    at += (num * kVectorBytes[opcode & 0xFu] + 3u) & ~3u;
                else
                    at += vif1UnpackBytes(uint8_t(opcode), uint8_t(num), now);
            }
            else if (opcode == 0x20u) // STMASK
                at += 4u;
            else if (opcode == 0x30u || opcode == 0x31u) // STROW / STCOL
                at += 16u;
            else if (opcode == 0x4Au) // MPG
                at += (num == 0u ? 256u : num) * 8u;
            else if (opcode == 0x50u || opcode == 0x51u) // DIRECT / DIRECTHL
            {
                at += uint64_t(imm == 0u ? 65536u : imm) * 16u;
                directEnd = at;
            }
        }
        next = at;
        cycle = now;
    }

    // The whole chain went by. False, with nothing changed: the shadows are not the ones that it started from.
    bool finish(Vif1Shadow &shadow, size_t size) const
    {
        if (shadow.maskShadow != from.maskShadow || shadow.cycleShadow != from.cycleShadow || shadow.pendingDirectQw != from.pendingDirectQw)
            return false;
        shadow.maskShadow = mask;
        shadow.cycleShadow = cycle;
        // The chain ends inside a DIRECT: whole qwords of it that are still to come.
        shadow.pendingDirectQw = next > size && next == directEnd ? uint32_t((next - size + 15u) / 16u) : 0u;
        shadow.fifoPacketsShadow -= std::min(shadow.fifoPacketsShadow, releases); // each unmask releases one packet
        return true;
    }

private:
    Vif1Shadow from;
    bool mask = false;
    uint32_t cycle = 0u, releases = 0u;
    uint64_t next = 0u, directEnd = 0u; // where the next command starts; where the last DIRECT, or the rest of one, ends
};
