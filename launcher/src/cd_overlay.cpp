#include "cd_overlay.h"
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>
#include <vector>

namespace fs = std::filesystem;

namespace launcher
{
    namespace
    {
        constexpr char kMagic[8] = {'P', 'S', '2', 'X', 'O', 'V', 'L', '1'};
        constexpr size_t kHeaderSize = 12, kRangeSize = 20;    // magic, u32 count; u64 image offset, u32 size, u64 data position
        constexpr size_t kArcIndex = 0x14, kArcEntrySize = 16; // u32 hash, offset, stored size, unpacked size
        // The main-menu textures. The translation redraws them in place, so the original file has the unpacked size of
        // ours; a disc with another size has a menu of its own (other textures, other layout), which has to stay.
        constexpr uint32_t kMenuTextures = 0x2fe3;

        template <typename T>
        T get(const std::vector<char> &b, size_t at)
        {
            T v{};
            std::memcpy(&v, b.data() + at, sizeof v);
            return v;
        }

        template <typename T>
        void put(std::vector<char> &b, size_t at, T v) { std::memcpy(b.data() + at, &v, sizeof v); }

        struct Archive
        {
            uint64_t base = 0, size = 0; // SH.ARC in the disc image, in bytes
            std::vector<char> index;
            size_t count() const { return index.size() / kArcEntrySize; }
            uint32_t field(size_t entry, size_t n) const { return get<uint32_t>(index, entry * kArcEntrySize + n * 4); }
        };

        bool readArchive(const fs::path &discDir, Archive &arc)
        {
            std::ifstream layout(discDir / ".layout");
            for (std::string line; std::getline(layout, line);)
            {
                std::istringstream row(line);
                std::string kind, name;
                uint64_t lba = 0, size = 0;
                if (row >> kind >> lba >> size >> name && kind == "F" && name == "SH.ARC")
                {
                    arc.base = lba * 2048u;
                    arc.size = size;
                }
            }
            std::ifstream in(discDir / "SH.ARC", std::ios::binary);
            std::vector<char> head(kArcIndex);
            if (!arc.size || !in.read(head.data(), std::streamsize(head.size())))
                return false;
            const uint64_t bytes = uint64_t(get<uint32_t>(head, 4)) * kArcEntrySize;
            if (!bytes || bytes > arc.size)
                return false;
            arc.index.resize(size_t(bytes));
            return bool(in.read(arc.index.data(), std::streamsize(arc.index.size())));
        }

        // The entry with this hash, looking first where the original disc has it.
        size_t findEntry(const Archive &arc, uint32_t hash, uint64_t expected)
        {
            if (expected < arc.count() && arc.field(size_t(expected), 0) == hash)
                return size_t(expected);
            size_t i = 0;
            while (i < arc.count() && arc.field(i, 0) != hash)
                ++i;
            return i;
        }

        uint64_t slotSize(const Archive &arc, uint32_t offset)
        {
            uint64_t end = arc.size;
            for (size_t i = 0; i < arc.count(); ++i)
                if (const uint32_t other = arc.field(i, 1); other > offset && other < end)
                    end = other;
            return end > offset ? end - offset : 0;
        }
    }

    OverlayFit fitOverlay(const fs::path &overlay, const fs::path &discDir, const fs::path &out)
    {
        std::ifstream in(overlay, std::ios::binary);
        std::vector<char> data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        Archive arc;
        if (data.size() < kHeaderSize || std::memcmp(data.data(), kMagic, sizeof kMagic) != 0 || !readArchive(discDir, arc))
            return OverlayFit::Incompatible;
        const size_t count = get<uint32_t>(data, 8);
        if (count % 2 || count > (data.size() - kHeaderSize) / kRangeSize)
            return OverlayFit::Incompatible;

        // The ranges come in pairs: a file's 16-byte entry in the SH.ARC index, then the file itself.
        bool moved = false;
        size_t kept = 0; // ranges written so far; the data stays where it is
        for (size_t i = 0; i < count; i += 2)
        {
            const size_t entryRange = kHeaderSize + i * kRangeSize, fileRange = entryRange + kRangeSize;
            const uint64_t entryAt = get<uint64_t>(data, entryRange), entryData = get<uint64_t>(data, entryRange + 12);
            const uint64_t fileAt = get<uint64_t>(data, fileRange);
            const uint32_t fileSize = get<uint32_t>(data, fileRange + 8);
            if (get<uint32_t>(data, entryRange + 8) != kArcEntrySize || entryData > data.size() - kArcEntrySize)
                return OverlayFit::Incompatible;
            const uint32_t hash = get<uint32_t>(data, size_t(entryData)), offset = get<uint32_t>(data, size_t(entryData) + 4);
            if (fileAt < offset || entryAt < fileAt - offset + kArcIndex)
                return OverlayFit::Incompatible;
            const size_t entry = findEntry(arc, hash, (entryAt - (fileAt - offset) - kArcIndex) / kArcEntrySize);
            if (entry == arc.count())
                return OverlayFit::Incompatible;
            if (hash == kMenuTextures && arc.field(entry, 3) != get<uint32_t>(data, size_t(entryData) + 12))
            {
                moved = true;
                continue;
            }
            const uint32_t newOffset = arc.field(entry, 1);
            if (fileSize > slotSize(arc, newOffset))
                return OverlayFit::Incompatible;
            const uint64_t newEntryAt = arc.base + kArcIndex + entry * kArcEntrySize, newFileAt = arc.base + newOffset;
            moved |= newEntryAt != entryAt || newFileAt != fileAt;
            put(data, entryRange, newEntryAt);
            put(data, fileRange, newFileAt);
            put(data, size_t(entryData) + 4, newOffset);
            std::memmove(data.data() + kHeaderSize + kept * kRangeSize, data.data() + entryRange, 2 * kRangeSize);
            kept += 2;
        }
        if (!kept)
            return OverlayFit::Incompatible;
        put(data, 8, uint32_t(kept));
        if (!moved)
            return OverlayFit::Original;
        std::ofstream o(out, std::ios::binary | std::ios::trunc);
        o.write(data.data(), std::streamsize(data.size()));
        o.close();
        return o ? OverlayFit::Rebased : OverlayFit::Incompatible;
    }
}
