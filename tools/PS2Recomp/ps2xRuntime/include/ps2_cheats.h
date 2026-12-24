#ifndef PS2_CHEATS_H
#define PS2_CHEATS_H

#include <atomic>
#include <cstdint>
#include <span>

// The cheats page of the in-game menu (ps2_debug_panel.cpp) draws whatever the game's module registered here, so the
// runtime knows nothing about any game. The menu only sets these flags; the game's module reads them on the guest
// thread and is the only one that writes to the game's memory. Nothing is saved: every cheat starts switched off.
namespace ps2_cheats
{
    struct Toggle
    {
        const char *label = "";
        const char *help = "";
        std::atomic<bool> on{false};
    };

    // Done once, on the game's next frame after the menu closes.
    struct Action
    {
        const char *label = "";
        const char *help = "";
        std::atomic<bool> requested{false};
    };

    struct Page
    {
        std::span<Toggle> toggles;
        std::span<Action> actions;
        bool (*inGame)(const uint8_t *rdram) = nullptr; // a player exists, so an action has something to act on
    };

    inline Page &page()
    {
        static Page registered;
        return registered;
    }

    inline bool available() { return !page().toggles.empty() || !page().actions.empty(); }

    inline int activeCount()
    {
        int count = 0;
        for (const Toggle &toggle : page().toggles)
            count += toggle.on.load(std::memory_order_relaxed) ? 1 : 0;
        return count;
    }

    inline void switchAllOff()
    {
        for (Toggle &toggle : page().toggles)
            toggle.on.store(false, std::memory_order_relaxed);
    }
}

#endif // PS2_CHEATS_H
