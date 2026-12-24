// ninja -C launcher/build disc_elf_test && launcher/build/disc_elf_test
#include "../src/disc_elf.h"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>

namespace fs = std::filesystem;

namespace
{
    int failures = 0;

    void check(bool ok, const char *what)
    {
        std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
        failures += !ok;
    }

    void write(const fs::path &p, const std::string &text) { std::ofstream(p, std::ios::binary) << text; }

    std::string read(const fs::path &p)
    {
        std::ifstream in(p, std::ios::binary);
        return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    }
}

int main()
{
    const fs::path dir = fs::temp_directory_path() / "sho_disc_elf_test";
    fs::remove_all(dir);
    fs::create_directories(dir / "disc");
    const fs::path disc = dir / "disc" / "GAME", elf = dir / "orig" / "GAME", card = dir / "orig" / "mc0";

    check(!updateElfFromDisc(disc, elf), "nothing to run without a disc or a copy");
    write(disc, "first disc");
    check(updateElfFromDisc(disc, elf) && read(elf) == "first disc", "the first start copies it from the disc");
    write(card, "saves");
    write(disc, "other disc");
    check(updateElfFromDisc(disc, elf) && read(elf) == "other disc", "another disc of the same size replaces it");
    check(read(card) == "saves", "the memory card beside it is left alone");
    const auto time = fs::last_write_time(elf);
    check(updateElfFromDisc(disc, elf) && fs::last_write_time(elf) == time, "the same disc writes nothing");
    fs::remove(disc);
    check(updateElfFromDisc(disc, elf) && read(elf) == "other disc", "without the disc the copy is kept");

    fs::remove_all(dir);
    std::printf("%d failures\n", failures);
    return failures ? 1 : 0;
}
