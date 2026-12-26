#pragma once
#include <filesystem>
#include <string>

namespace launcher
{
    // The translation overlays (tools/loc/build_ptbr.py) replace files inside SH.ARC at fixed places of the original
    // NTSC-U disc image. In a modified image (a fan translation, for instance) the same files sit elsewhere in SH.ARC,
    // and the original offsets would overwrite their neighbours. This finds each file again by its hash. An image with
    // its own main menu keeps its menu textures.
    enum class OverlayFit
    {
        Original,   // the disc has the original positions: use the overlay as it is
        Rebased,    // written to `out` for this disc
        Incompatible // a file is missing or its slot is too small: run without the overlay
    };

    // `discDir` is the folder the launcher extracted (.layout and SH.ARC).
    OverlayFit fitOverlay(const std::filesystem::path &overlay, const std::filesystem::path &discDir, const std::filesystem::path &out);
}
