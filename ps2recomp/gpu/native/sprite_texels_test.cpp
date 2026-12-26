// Compares the texel each screen pixel of an unfiltered sprite shows with the one the GS reads for that game pixel.
//   clang++ -std=c++20 -I ps2recomp/gpu/native ps2recomp/gpu/native/sprite_texels_test.cpp -o sprite_texels_test
#include "sprite_texels.h"
#include <cstdio>
#include <initializer_list>

int main()
{
    struct Case { const char *name; double x0, x1, u0, u1; };
    const Case cases[] = {{"1:1", 303, 319, 142, 158}, {"1:1, texel centres", 303, 319, 142.5, 158.5}, {"map, 2x", -1, 31, 363, 379}, {"map, fractional", 149.3125, 199.0625, 362, 378},
                          {"16x", 10, 266, 32, 48}, {"640x", 0, 640, 5, 6}, {"640x mirrored", 0, 640, 6, 5}, {"reduced", 20, 28, 64, 80}, {"reduced, fractional", 20.4375, 27.9375, 64, 80},
                          {"mirrored 1:1", 40, 56, 32, 16}, {"mirrored 2x", 40, 72, 32, 16}, {"mirrored, reduced", 40, 48, 32, 16}};
    int failures = 0;
    for (const Case &c : cases)
        for (const int scale : {1, 2, 6})
        {
            const float size = 512.0f;
            const double exact = (c.u1 - c.u0) / (c.x1 - c.x0);
            float x0 = float(c.x0), x1 = float(c.x1), s0 = float(c.u0) / size, s1 = float(c.u1) / size;
            bool perGamePixel = false; // the shader samples where the game's own pixel does (nativeTexel)
            if (scale > 1) // as in Renderer::sprite()
            {
                const float ds = (s1 - s0) / (x1 - x0) * 0.5f;
                x0 -= 0.5f; x1 -= 0.5f; s0 -= ds; s1 -= ds;
                if (std::fabs(exact) > 1.05)
                {
                    const float slope = (s1 - s0) / (x1 - x0), a = std::ceil(x0 + 0.5f) - 0.5f, b = std::ceil(x1 + 0.5f) - 0.5f;
                    s0 += slope * (a - x0); s1 += slope * (b - x1);
                    x0 = a; x1 = b;
                    perGamePixel = true;
                }
                else
                    gsn::keepInsideTexels(x0, x1, s0, s1, size, float(scale));
            }
            const float slope = (s1 - s0) / (x1 - x0) * size, nudge = gsn::texelNudge(slope, float(scale)) / size;
            s0 += nudge; s1 += nudge;
            const int firstPixel = int(std::ceil(c.x0)), lastPixel = int(std::ceil(c.x1)) - 1;
            const auto gs = [&](int pixel) { return int(std::floor(c.u0 + (pixel - c.x0) * exact)); };
            const int low = std::min(gs(firstPixel), gs(lastPixel)), high = std::max(gs(firstPixel), gs(lastPixel));
            int pixels = 0, other = 0, outside = 0, far = 0;
            for (int k = (firstPixel - 2) * scale; k < (lastPixel + 3) * scale; ++k)
            {
                const double at = scale == 1 ? k : (k + 0.5) / scale - 0.5; // vertexMain puts x at x + 1/2
                if (at < x0 || at >= x1)
                    continue;
                const int pixel = int(std::floor(double(k) / scale));
                const double where = perGamePixel ? pixel : at;
                const int texel = int(std::floor((double(s0) + (double(s1) - s0) * (where - x0) / (double(x1) - x0)) * size));
                const int wanted = gs(std::clamp(pixel, firstPixel, lastPixel));
                ++pixels;
                other += texel != wanted;
                outside += texel < low || texel > high;
                far += std::abs(texel - wanted) > 1;
            }
            // At the game's resolution, reduced and at 1:1 it is the same texel. Enlarged at a higher resolution, the
            // border between two texels may sit within a game pixel, but only texels the GS reaches are shown.
            const bool same = scale == 1 || std::fabs(exact) >= 1.0;
            const bool good = pixels > 0 && outside == 0 && far == 0 && (!same || other == 0);
            failures += !good;
            std::printf("%-4s %-22s %dx: %5d pixels, %d not the game pixel's texel, %d outside the sprite's\n", good ? "ok" : "FAIL", c.name, scale, pixels, other, outside);
        }
    std::printf("%d failures\n", failures);
    return failures != 0;
}
