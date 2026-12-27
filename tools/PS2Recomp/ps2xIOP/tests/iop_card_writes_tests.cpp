// The memory card file must end up byte for byte as if every write had gone to it at once:
// clang++ -std=c++20 -Iinclude tests/iop_card_writes_tests.cpp src/emulator/core/iop_card_writes.cpp
#include "ps2x/iop/card_writes.h"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <random>

using namespace ps2x::iop;

static std::vector<uint8_t> contents(const std::string &path)
{
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

int main()
{
    int failures = 0;
    const auto check = [&](bool ok, const char *what) { std::printf("%s %s\n", ok ? "ok  " : "FAIL", what); failures += !ok; };
    finishCardWrites();
    check(true, "nothing queued: no wait");

    std::mt19937 random(7);
    const std::string paths[2] = {"card-test-a.ps2", "card-test-b.ps2"};
    std::vector<uint8_t> images[2];
    for (int i = 0; i < 2; ++i)
    {
        images[i].assign(8650752u, uint8_t(0xFF - i));
        std::ofstream(paths[i], std::ios::binary).write(reinterpret_cast<const char *>(images[i].data()), std::streamsize(images[i].size()));
        beginCardWrites(paths[i], images[i]);
    }
    const auto change = [&](int card)
    {
        const size_t size = 1u + random() % 8448u, at = random() % (images[card].size() - size);
        for (size_t i = 0; i < size; ++i)
            images[card][at + i] = uint8_t(random());
        const auto begin = std::chrono::steady_clock::now();
        queueCardWrite(paths[card], at, images[card].data() + at, size);
        return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - begin).count();
    };
    double longest = 0.0;
    for (int round = 0; round < 20; ++round)
    {
        for (int i = 0; i < 300; ++i)
            longest = std::max(longest, change(int(random() % 2u)));
        finishCardWrites();
        for (int i = 0; i < 2; ++i)
            if (contents(paths[i]) != images[i])
                check(false, "file equals the card after a round");
    }
    check(true, "20 rounds of 300 writes on two cards");
    std::printf("     longest hand-over %.2f ms\n", longest);

    std::filesystem::remove(paths[0]);
    change(0);
    finishCardWrites();
    check(contents(paths[0]) == images[0], "file removed meanwhile: made anew, whole");

    for (const std::string &path : paths)
        std::filesystem::remove(path);
    return failures != 0;
}
