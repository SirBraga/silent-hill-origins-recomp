// The room's ambience stayed silent after a save was loaded, until the first door.
//
// While a room changes (ZoneTransitionBegin to ZoneTransitionEnd), the sound manager keeps the sounds asked for in a
// list, because the room's sound banks are loaded only after the room starts (step 17, after ZoneActivate). The end is
// sent by the screen fade: 0x1EFD78 sends it if the fade remembers that a change began.
//
// When a save is loaded, the change begins and only then the load menu closes, with a fade of its own: that one sends
// the end, before the room has started. The ambience is then asked for with nothing keeping it, its bank is not there
// yet, the call fails (0x10D460) and nothing asks again. With a new game the menu closes first and all is well.
//
// If a loaded room starts with the change already ended, the hold is now put back, in the manager and in the fade. The
// fade that shows the room then sends the end, and the manager starts what the room asked for, as with a new game. No
// event is sent from here. SHO_LOAD_AMBIENCE=0 disables.
//
// SHO_EVENT_TRACE=1 prints the game's events (up to 60 times each) and the calls between a sound and its voice.
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "game_overrides.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <map>
#include <string>
#include <utility>

namespace
{
    constexpr uint32_t kSendEvent = 0x1FF460u; // (message: event, data)
    constexpr uint32_t kManagerHold = 0x13F0u;
    constexpr uint32_t kManagerPointer = 0x3382F0u;
    constexpr uint32_t kLoadGameEvent = 0x6F86D0u;
    constexpr uint32_t kZoneActivateEvent = 0x6BF880u;
    constexpr uint32_t kFadePointer = 0x6B4120u;
    constexpr uint32_t kFadeInTransition = 0x48u;
    constexpr uint32_t kEventName = 0x14u;

    PS2Runtime::RecompiledFunction g_sendEvent = nullptr;
    bool g_loadAmbience = true;
    bool g_eventTrace = false;
    bool g_loadingRoom = false; // from the load of a save to the start of its room

    uint32_t loadRead32(const uint8_t *rdram, uint32_t address)
    {
        uint32_t value = 0u;
        address &= 0x1FFFFFFFu;
        if (address <= PS2_RAM_SIZE - sizeof(value))
            std::memcpy(&value, rdram + address, sizeof(value));
        return value;
    }

    void loadWrite32(uint8_t *rdram, uint32_t address, uint32_t value)
    {
        address &= 0x1FFFFFFFu;
        if (address <= PS2_RAM_SIZE - sizeof(value))
            std::memcpy(rdram + address, &value, sizeof(value));
    }

    std::string loadReadText(const uint8_t *rdram, uint32_t address)
    {
        std::string text;
        address &= 0x1FFFFFFFu;
        while (address != 0u && address < PS2_RAM_SIZE && rdram[address] >= 32u && rdram[address] < 127u && text.size() < 48u)
            text.push_back(static_cast<char>(rdram[address++]));
        return text;
    }

    void traceEvent(const uint8_t *rdram, const R5900Context *ctx)
    {
        const uint32_t message = getRegU32(ctx, 4);
        const uint32_t event = loadRead32(rdram, message);
        static std::map<uint32_t, uint32_t> sent;
        if (event == 0u || ++sent[event] > 60u)
            return;
        uint32_t listeners = 0u;
        for (uint32_t link = loadRead32(rdram, event); link != 0u && listeners < 200u; link = loadRead32(rdram, link))
            ++listeners;
        std::fprintf(stderr, "[event] %s data=%x ra=%x listeners=%u\n", loadReadText(rdram, loadRead32(rdram, event + kEventName)).c_str(),
                     loadRead32(rdram, message + 4u), getRegU32(ctx, 31), listeners);
    }

    void reopenTransition(uint8_t *rdram)
    {
        const uint32_t manager = loadRead32(rdram, kManagerPointer);
        const uint32_t fade = loadRead32(rdram, kFadePointer);
        if (manager == 0u || fade == 0u || loadRead32(rdram, manager + kManagerHold) != 0u || loadRead32(rdram, fade + kFadeInTransition) != 0u)
            return;
        loadWrite32(rdram, manager + kManagerHold, 1u);
        loadWrite32(rdram, fade + kFadeInTransition, 1u);
        if (g_eventTrace)
            std::fprintf(stderr, "[load] the room's sounds are held until its transition ends\n");
    }

    void sendEventThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (ctx->pc == kSendEvent)
        {
            const uint32_t event = loadRead32(rdram, getRegU32(ctx, 4));
            if (g_eventTrace)
                traceEvent(rdram, ctx);
            if (event != 0u && event == loadRead32(rdram, kLoadGameEvent))
                g_loadingRoom = true;
            else if (g_loadingRoom && event != 0u && event == loadRead32(rdram, kZoneActivateEvent))
            {
                g_loadingRoom = false;
                if (g_loadAmbience)
                    reopenTransition(rdram);
            }
        }
        g_sendEvent(rdram, ctx, runtime);
    }

    constexpr uint32_t kTracedCalls[] = {0x10C500u, 0x10D460u, 0x10C278u, 0x1D9638u, 0x1D9A00u, 0x203C68u};
    PS2Runtime::RecompiledFunction g_tracedCalls[std::size(kTracedCalls)] = {};

    template <size_t Index>
    void tracedCallThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const bool entry = ctx->pc == kTracedCalls[Index];
        const uint32_t a0 = getRegU32(ctx, 4), a1 = getRegU32(ctx, 5), ra = getRegU32(ctx, 31);
        const std::string name = loadReadText(rdram, kTracedCalls[Index] == 0x1D9638u ? a0 : kTracedCalls[Index] == 0x203C68u ? a1 : loadRead32(rdram, a1));
        g_tracedCalls[Index](rdram, ctx, runtime);
        if (!entry)
            return;
        const uint32_t manager = loadRead32(rdram, kManagerPointer);
        std::fprintf(stderr, "[cue] %x(%x, %x) '%s' = %x%s ra=%x on=%x hold=%x\n", kTracedCalls[Index], a0, a1, name.c_str(), getRegU32(ctx, 2),
                     ctx->pc == ra ? "" : " (open)", ra, loadRead32(rdram, manager + 0xCu), loadRead32(rdram, manager + kManagerHold));
    }

    template <size_t... Index>
    void traceCalls(PS2Runtime &runtime, std::index_sequence<Index...>)
    {
        ((g_tracedCalls[Index] = runtime.lookupFunction(kTracedCalls[Index]),
          g_tracedCalls[Index] ? (void)runtime.replaceFunction(kTracedCalls[Index], &tracedCallThunk<Index>) : (void)0),
         ...);
    }

    void applyShoLoadSound(PS2Runtime &runtime)
    {
        const char *ambience = std::getenv("SHO_LOAD_AMBIENCE");
        const char *trace = std::getenv("SHO_EVENT_TRACE");
        g_loadAmbience = !ambience || ambience[0] != '0';
        g_eventTrace = trace && trace[0] == '1';
        if (!g_loadAmbience && !g_eventTrace)
            return;
        g_sendEvent = runtime.lookupFunction(kSendEvent);
        if (!g_sendEvent)
            return;
        runtime.replaceFunction(kSendEvent, &sendEventThunk);
        if (g_eventTrace)
            traceCalls(runtime, std::make_index_sequence<std::size(kTracedCalls)>{});
    }
}

PS2_REGISTER_GAME_OVERRIDE("Silent Hill Origins load sound", "SLUS_217.31", 0x001F61E0u, 0u, applyShoLoadSound)
