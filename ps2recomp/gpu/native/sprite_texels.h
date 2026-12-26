#pragma once
// Which texels an unfiltered sprite shows, one axis at a time. Test: sprite_texels_test.cpp.
#include <algorithm>
#include <cmath>

namespace gsn
{
    // The GS's own sample may fall exactly on the border of two texels and belongs to the second one; the GPU's
    // interpolation is a hair short of it at times. This much further (in texels) it is not, and never as far as the
    // next texel: at most a quarter of the step from one screen pixel to the next. slope: texels per game pixel.
    inline float texelNudge(float slope, float scale)
    {
        return std::min(1.0f / 128.0f, std::fabs(slope) / scale * 0.25f);
    }

    // A sprite at a higher resolution: x0..x1 its edges (half a game pixel up or left of the outline) and s0..s1 the
    // texture across it (size texels being 1). The screen pixels around the first and the last game pixel may not show a
    // texel the GS does not reach: Silent Hill Origins' maps are 16x16 tiles of an atlas, and the texel before a tile
    // belongs to another one (lines between the tiles).
    inline void keepInsideTexels(float &x0, float &x1, float &s0, float &s1, float size, float scale)
    {
        const float slope = (s1 - s0) / (x1 - x0) * size;
        const float firstPixel = std::ceil(x0 + 0.5f), lastPixel = std::ceil(x1 + 0.5f) - 1.0f;
        if (lastPixel < firstPixel)
            return;
        const float nudge = texelNudge(slope, scale), u0 = s0 * size, u1 = s1 * size;
        const float firstTexel = std::floor(u0 + (firstPixel - x0) * slope + nudge), lastTexel = std::floor(u0 + (lastPixel - x0) * slope + nudge);
        const float low = std::min(firstTexel, lastTexel), high = std::max(firstTexel, lastTexel) + 1.0f;
        float a = std::min(u0, u1), b = std::max(u0, u1);
        // Moved as a whole first, so the texels keep their size; cut only when it does not fit.
        const float shift = a < low ? low - a : b > high ? high - b : 0.0f;
        a = std::max(a + shift, low);
        b = std::min(b + shift, high);
        s0 = (slope < 0.0f ? b : a) / size;
        s1 = (slope < 0.0f ? a : b) / size;
    }
}
