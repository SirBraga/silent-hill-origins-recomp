// clang++ -std=c++20 -O2 auto_scale_test.cpp -o auto_scale_test && ./auto_scale_test
#include "auto_scale.h"

#include <cstdio>
#include <functional>

static int failures = 0;
static void check(bool ok, const char *what)
{
    std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
    failures += ok ? 0 : 1;
}

struct Run
{
    AutoScale chooser;
    AutoScale::Totals totals;
    uint64_t now = 1000000000ull;
    uint32_t scale = 4, changes = 0;
    double lost = 0.0;      // seconds spent under 95% of the frames asked for
    double screen = 1000.0; // the display's own rate
    double lentAbove = 2.0; // the GPU is lent out (the wait counted in the window's part) when busier than this
    // `cost`: ms of GPU per frame at 4x.
    void play(double seconds, double hz, const std::function<double(double)> &cost, uint32_t lowest = 2, uint32_t highest = 4)
    {
        const uint64_t begin = now, end = now + uint64_t(seconds * 1e9);
        while (now < end)
        {
            const double work = cost(double(now - begin) / 1e9) * double(scale * scale) / 16.0 * 1e6, wanted = 1e9 / hz;
            double frame = std::max(wanted, work), all = work;
            if (work / wanted > lentAbove)
                frame = all = std::max(frame, wanted * 1.45);
            if (1e9 / screen > frame)
                frame = all = 1e9 / screen; // waits for the screen
            now += uint64_t(frame);
            lost += frame > wanted / 0.95 ? frame / 1e9 : 0.0;
            totals.own += uint64_t(work);
            totals.all += uint64_t(all);
            ++totals.frames;
            const uint32_t next = chooser.step(now, totals, hz, scale, lowest, highest);
            changes += next != scale ? 1u : 0u;
            scale = next;
        }
    }
};

int main()
{
    { Run r; r.play(60, 165, [](double) { return 3.0; }); check(r.scale == 4 && r.changes == 0, "a light scene stays at the chosen size"); }
    { Run r; r.play(1, 165, [](double) { return 7.0; }); check(r.scale == 3 && r.lost < 0.3, "a heavy scene goes down one step at once"); }
    { Run r; r.play(120, 165, [](double) { return 5.6; }); check(r.scale == 3 && r.changes == 1, "a scene at the limit goes down once and does not swing"); }
    { Run r; r.play(2, 165, [](double) { return 15.0; }); check(r.scale == 2, "a much heavier scene goes down twice"); }
    { Run r; r.play(5, 165, [](double) { return 60.0; }); check(r.scale == 2, "never below the lowest size"); }
    { Run r; r.play(3, 165, [](double) { return 7.0; }); r.play(15, 165, [](double) { return 2.0; }); check(r.scale == 4, "comes back when the scene is light again"); }
    { Run r; r.play(60, 60, [](double) { return 7.0; }); check(r.scale == 4 && r.changes == 0, "the same cost fits at 60"); }
    { Run r; r.play(1, 165, [](double) { return 3.0; }); r.play(1, 165, [](double) { return 3.0; }, 2, 3); check(r.scale == 3, "a lower choice in the menu takes effect"); }
    { Run r; r.scale = 1; r.play(5, 165, [](double) { return 200.0; }, 2, 1); check(r.scale == 1, "1x chosen: nothing to lower"); }
    { Run r; r.lentAbove = 0.7; r.play(1, 165, [](double) { return 4.6; }); check(r.scale == 3 && r.lost < 0.4, "frames lost to a GPU lent to other programs: goes down"); }
    { Run r; r.lentAbove = 0.7; r.play(300, 165, [](double) { return 4.6; }); check(r.scale == 3 && r.changes == 1 && r.lost < 0.4, "and stays down while the larger size would lose them again"); }
    { Run r; r.lentAbove = 0.3; r.play(600, 165, [&r](double) { return r.scale == 4 ? 4.6 : 1.9; }); check(r.lost < 3.0, "a larger size that keeps failing is tried less and less"); }
    { Run r; r.play(1, 165, [](double) { return 7.0; }); r.play(30, 165, [](double t) { return t > 5.0 && t < 5.02 ? 30.0 : 6.5; }); check(r.scale == 3 && r.changes == 1, "one stall at the lowered size changes nothing"); }
    { Run r; r.lentAbove = 0.6; r.play(1, 165, [](double) { return 4.0; }); check(r.scale == 3, "frames lost with the GPU two thirds busy: goes down"); }
    { Run r; r.screen = 60; r.play(300, 120, [](double) { return 3.0; }); check(r.scale == 4 && r.changes <= 10, "a screen slower than the game is not taken for a slow GPU"); }
    return failures != 0;
}
