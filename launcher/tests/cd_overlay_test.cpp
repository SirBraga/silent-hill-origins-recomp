// ninja -C launcher/build cd_overlay_test && launcher/build/cd_overlay_test
#include "../src/cd_overlay.h"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using Bytes = std::vector<char>;
struct Entry { uint32_t hash, offset, stored, unpacked; };

namespace
{
    constexpr uint64_t kLba = 100, kBase = kLba * 2048;
    int failures = 0;

    void check(bool ok, const char *what)
    {
        std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
        failures += !ok;
    }

    template <typename T>
    void append(Bytes &b, T v) { const char *p = reinterpret_cast<const char *>(&v); b.insert(b.end(), p, p + sizeof v); }

    void write(const fs::path &p, const Bytes &b) { std::ofstream(p, std::ios::binary).write(b.data(), std::streamsize(b.size())); }

    Bytes read(const fs::path &p)
    {
        std::ifstream in(p, std::ios::binary);
        return Bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    }

    void writeDisc(const fs::path &dir, const std::vector<Entry> &entries)
    {
        Bytes arc{'A', '2', '.', '0'};
        append(arc, uint32_t(entries.size()));
        arc.resize(0x14);
        for (const Entry &e : entries) append(arc, e);
        arc.resize(4096);
        write(dir / "SH.ARC", arc);
        std::ofstream(dir / ".layout") << "PS2XDISC 1 1000\nF " << kLba << " 4096 SH.ARC\n";
    }

    // Replaces hash 22, at entry 1 and offset 1000 of the original disc, by `payload`.
    void writeOverlay(const fs::path &p, const std::string &payload)
    {
        Bytes b{'P', 'S', '2', 'X', 'O', 'V', 'L', '1'};
        append(b, uint32_t(2));
        const uint64_t data = 12 + 2 * 20;
        append(b, uint64_t(kBase + 0x14 + 16)); append(b, uint32_t(16)); append(b, data);
        append(b, uint64_t(kBase + 1000)); append(b, uint32_t(payload.size())); append(b, data + 16);
        append(b, Entry{22, 1000, uint32_t(payload.size()), 77});
        b.insert(b.end(), payload.begin(), payload.end());
        write(p, b);
    }
}

int main()
{
    const fs::path dir = fs::temp_directory_path() / "sho_cd_overlay_test";
    fs::create_directories(dir);
    const fs::path overlay = dir / "in.ovl", out = dir / "out.ovl";
    std::error_code ec;
    fs::remove(out, ec);
    writeOverlay(overlay, "translated");

    writeDisc(dir, {{11, 500, 9, 9}, {22, 1000, 9, 9}, {33, 1500, 9, 9}});
    check(launcher::fitOverlay(overlay, dir, out) == launcher::OverlayFit::Original && !fs::exists(out), "original disc keeps the overlay");

    writeDisc(dir, {{11, 500, 9, 9}, {22, 1100, 9, 9}, {33, 1500, 9, 9}});
    check(launcher::fitOverlay(overlay, dir, out) == launcher::OverlayFit::Rebased, "moved file is rebased");
    const Bytes b = read(out);
    uint64_t entryAt = 0, fileAt = 0;
    Entry e{};
    if (b.size() == 12 + 40 + 16 + 10)
    {
        std::memcpy(&entryAt, b.data() + 12, 8);
        std::memcpy(&fileAt, b.data() + 32, 8);
        std::memcpy(&e, b.data() + 52, 16);
    }
    check(entryAt == kBase + 0x14 + 16 && fileAt == kBase + 1100, "ranges point at the new place");
    check(e.hash == 22 && e.offset == 1100 && e.stored == 10 && e.unpacked == 77, "index entry has the new offset only");
    check(b.size() == 78 && std::string(b.end() - 10, b.end()) == "translated", "file contents unchanged");

    writeDisc(dir, {{22, 1000, 9, 9}, {11, 500, 9, 9}});
    check(launcher::fitOverlay(overlay, dir, out) == launcher::OverlayFit::Rebased, "reordered index is found by hash");
    writeDisc(dir, {{11, 500, 9, 9}, {22, 1000, 9, 9}, {33, 1009, 9, 9}});
    check(launcher::fitOverlay(overlay, dir, out) == launcher::OverlayFit::Incompatible, "slot too small is refused");
    writeDisc(dir, {{11, 500, 9, 9}});
    check(launcher::fitOverlay(overlay, dir, out) == launcher::OverlayFit::Incompatible, "missing file is refused");
    write(overlay, {'x'});
    check(launcher::fitOverlay(overlay, dir, out) == launcher::OverlayFit::Incompatible, "damaged overlay is refused");

    fs::remove_all(dir, ec);
    return failures != 0;
}
