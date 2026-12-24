#include "disc_elf.h"

#include <algorithm>
#include <fstream>
#include <iterator>

namespace fs = std::filesystem;

namespace
{
    bool sameContents(const fs::path &a, const fs::path &b)
    {
        std::error_code ec;
        const auto size = fs::file_size(a, ec);
        if (ec || size != fs::file_size(b, ec) || ec)
            return false;
        std::ifstream left(a, std::ios::binary), right(b, std::ios::binary);
        using Bytes = std::istreambuf_iterator<char>;
        return left && right && std::equal(Bytes(left), Bytes(), Bytes(right));
    }
}

bool updateElfFromDisc(const fs::path &fromDisc, const fs::path &elf)
{
    std::error_code ec;
    if (fs::exists(fromDisc, ec) && !sameContents(fromDisc, elf))
    {
        fs::create_directories(elf.parent_path(), ec);
        fs::copy_file(fromDisc, elf, fs::copy_options::overwrite_existing, ec);
        if (ec)
            return false;
    }
    return fs::exists(elf, ec);
}
