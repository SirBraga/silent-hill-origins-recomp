#pragma once

#include <algorithm>
#include <cstdint>

// Picks the internal resolution, so that a heavy scene costs sharpness and not frames.
//
// Down when work for the game keeps the GPU nearly all the time, or when frames are being lost while the GPU is behind
// (a full GPU is lent to the other programs for tens of ms at a time, and that shows only as waiting). The second sign can
// also be a screen slower than the game: if a step down brings no frames back, it is undone and not tried again for a while.
// Up slowly, and only when the larger size would leave plenty of room; a step up that did not last waits longer each time.
class AutoScale
{
public:
    static constexpr double kHigh = 0.85;                     // busier than this is about to lose frames
    static constexpr double kRoom = 0.72;                     // the larger size must be expected to stay under this
    static constexpr double kRoomOwn = 0.45;                  // the same without the waits, when those hide the room
    static constexpr double kLost = 0.95;                     // fewer than this share of the frames asked for: losing frames
    static constexpr double kBehind = 0.60;                   // while the GPU is kept this much, they may be lost to it
    static constexpr uint64_t kWindow = 60000000ull;          // each measurement of the load: 60 ms
    static constexpr uint64_t kLongWindow = 250000000ull;     // and of the frames
    static constexpr uint64_t kSettle = 150000000ull;         // after a change, the work of the old size drains
    static constexpr uint64_t kFirstWait = 10000000000ull;    // room for this long before going up
    static constexpr uint64_t kLongestWait = 600000000000ull; // however often it failed
    static constexpr uint64_t kProven = 60000000000ull;       // a size kept for this long was not a failure

    // All of these only grow: ns the GPU was kept by the game's work, the same with the window's part and its waits, frames.
    struct Totals
    {
        uint64_t own = 0, all = 0, frames = 0;
    };

    // The size to use from here on. `target`: frames a second asked for.
    uint32_t step(uint64_t now, const Totals &totals, double target, uint32_t scale, uint32_t lowest, uint32_t highest)
    {
        lowest = std::min(lowest, highest);
        if (scale > highest || scale < lowest)
        {
            restart(now, totals);
            undo = false;
            return std::clamp(scale, lowest, highest);
        }
        if (begin.at == 0u || now < settled)
        {
            begin = longBegin = {now, totals};
            return scale;
        }
        if (now - begin.at >= kWindow)
        {
            own = share(totals.own - begin.totals.own, now - begin.at);
            begin = {now, totals};
            const bool busy = own > kHigh;
            // One busy window can be a room loading; two in a row, or one with no time left, is the scene.
            if (busy && (busyBefore || own > 0.95) && scale > lowest)
                return down(now, totals, scale, false);
            busyBefore = busy;
        }
        if (now - longBegin.at < kLongWindow)
            return scale;
        const double seconds = double(now - longBegin.at) / 1e9;
        rate = double(totals.frames - longBegin.totals.frames) / seconds;
        all = share(totals.all - longBegin.totals.all, now - longBegin.at);
        const double ownLong = share(totals.own - longBegin.totals.own, now - longBegin.at);
        longBegin = {now, totals};
        const bool losing = rate < target * kLost && all > kBehind;
        if (undo)
        {
            undo = false;
            if (losing && rate < rateBefore * 1.05)
            {
                // Not the size: something else holds the frames back.
                noHelpWait = std::min(std::max(noHelpWait * 2u, uint64_t(30000000000ull)), kLongestWait);
                noHelpUntil = now + noHelpWait;
                restart(now, totals);
                return scale + 1u;
            }
        }
        // Below the first step sharpness is worth more: not for a single hiccup.
        const bool again = losingBefore;
        losingBefore = losing;
        if (losing && (again || scale == highest) && scale > lowest && now >= noHelpUntil)
        {
            rateBefore = rate;
            return down(now, totals, scale, true);
        }
        const double grown = double((scale + 1u) * (scale + 1u)) / double(scale * scale);
        if (raisedAt != 0u && now - raisedAt > kProven)
        {
            raisedAt = 0;
            wait = kFirstWait;
        }
        if (scale >= highest || losing || (all * grown > kRoom && ownLong * grown > kRoomOwn))
        {
            roomSince = 0;
            return scale;
        }
        if (roomSince == 0u)
            roomSince = now;
        if (now - roomSince < wait)
            return scale;
        raisedAt = now;
        restart(now, totals);
        return scale + 1u;
    }

    double own = 0.0, all = 0.0, rate = 0.0; // the last loads and frames a second measured

private:
    struct Mark
    {
        uint64_t at = 0;
        Totals totals;
    };
    Mark begin, longBegin;
    uint64_t settled = 0, roomSince = 0, raisedAt = 0, wait = kFirstWait, noHelpUntil = 0, noHelpWait = 0;
    double rateBefore = 0.0;
    bool busyBefore = false, losingBefore = false, undo = false;

    static double share(uint64_t part, uint64_t whole) { return double(part) / double(whole); }

    uint32_t down(uint64_t now, const Totals &totals, uint32_t scale, bool check)
    {
        if (raisedAt != 0u)
            wait = std::min(wait * 3u, kLongestWait);
        raisedAt = 0;
        undo = check;
        restart(now, totals);
        return scale - 1u;
    }
    void restart(uint64_t now, const Totals &totals)
    {
        begin = longBegin = {now, totals};
        settled = now + kSettle;
        roomSince = 0;
        busyBefore = losingBefore = false;
    }
};
