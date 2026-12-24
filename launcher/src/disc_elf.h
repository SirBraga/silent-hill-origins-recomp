#pragma once

#include <filesystem>

// The game's executable (ELF) is run from orig/, beside the memory card, but belongs to the disc: its tables say where
// each file is. Another disc image needs its own, or the game reads the wrong places and crashes after the menu.
// Copies the disc's executable over `elf` when they differ. Returns whether there is one to run; without the disc's,
// what is already there is kept.
bool updateElfFromDisc(const std::filesystem::path &fromDisc, const std::filesystem::path &elf);
