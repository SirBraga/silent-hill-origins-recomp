#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

// Memory card files, written by a thread of their own: the game saves page by page, and with the disc busy each page
// kept the game and its sound standing for up to a few tenths of a second. Writes reach the file in the order given.
namespace ps2x::iop
{
    // The whole card as it is in the file now. Before the first write to that file.
    void beginCardWrites(const std::string &path, const std::vector<uint8_t> &image);
    void queueCardWrite(const std::string &path, size_t at, const uint8_t *data, size_t size);
    // Returns once everything queued is in the files. Before reading a card again and before the process ends.
    void finishCardWrites();
}
