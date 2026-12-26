// The sound of a door opening was cut short when changing rooms.
//
// A room change is a queue of steps, one tried at a time; a step that returns 0 is tried again. Step 17 (0x17B8D0)
// throws the old room's sound banks away and stops all 64 voices, the door's included. Here the steps before it finish
// in 0.6 to 0.9 s, and the door's sound lasts up to 1.1 s.
//
// The step now answers "not yet" while the transition's own sound (CAudioTransitions, played by 0x10F670) is still
// playing, for at most SHO_DOOR_SOUND vertical blanks (tries are not paced: some 120 a second). A looped sound (the wait between
// opening and closing: a2 = 1, value 4 in the voice's flags) never ends by itself and is not waited for.
// Off by default: the cut may be the original game's. SHO_DOOR_SOUND=32 enables; SHO_DOOR_SOUND_TRACE=1 prints each
// change.
//
// The same sound could also be missing altogether, or start only after the room had loaded. The game stops the room's
// sounds with 64 sound updates in a row (0x10C278), and the driver's update (0x2EABD0) sends the voices to the IOP only
// if the IOP has answered the previous send. Recompiled code runs the 64 in less time than one answer takes, so the
// voice that starts the door could be left for the next update, 0.65 s later. When a voice waits to start and the answer
// is due, the update now lets up to 2 ms of console time go by for it. SHO_SOUND_START_WAIT=0 disables.
// Keep it on while the IOP gives back the time it ran ahead (PS2X_IOP_RPC_PAYBACK in iop_emulator.cpp): the answers come
// later then, and nearly every door needs the wait. Turning off only this one was not tested.
#include "ps2_runtime.h"
#include "game_overrides.h"
#include "runtime/ee_scheduler.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace
{
    constexpr uint32_t kDropBanksStep = 0x0017B8D0u;
    constexpr uint32_t kPlayTransition = 0x0010F670u; // (transition, sound, looped)
    constexpr uint32_t kTransitionVtable = 0x0068A318u;
    constexpr uint32_t kDoorVoicePlaying = 2u;
    constexpr uint32_t kDoorVoiceLooped = 4u;
    uint64_t g_doorMaxHeldFrames = 0u; // of 1/60 s

    PS2Runtime::RecompiledFunction g_dropBanksStep = nullptr;
    PS2Runtime::RecompiledFunction g_playTransition = nullptr;
    uint32_t g_transition = 0u; // the last one that played a sound that ends
    bool g_doorHolding = false;
    uint64_t g_doorHeldSince = 0u;
    bool g_doorTrace = false;

    uint32_t doorRead32(const uint8_t *rdram, uint32_t address)
    {
        uint32_t value;
        std::memcpy(&value, rdram + (address & 0x1FFFFFFu), 4);
        return value;
    }

    bool doorStillSounding(const uint8_t *rdram)
    {
        if (g_transition == 0u || doorRead32(rdram, g_transition + 0x3Cu) != kTransitionVtable)
            return false;
        const uint32_t voice = doorRead32(rdram, g_transition + 0x54u);
        return voice != 0u && (doorRead32(rdram, voice + 0x4Cu) & (kDoorVoicePlaying | kDoorVoiceLooped)) == kDoorVoicePlaying;
    }

    void playTransitionThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (ctx->pc == kPlayTransition)
        {
            const bool ends = getRegU32(ctx, 5) != 0u && getRegU32(ctx, 6) == 0u;
            g_transition = ends ? getRegU32(ctx, 4) : 0u;
            g_doorHolding = false;
        }
        g_playTransition(rdram, ctx, runtime);
    }

    void dropBanksStepThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (ctx->pc == kDropBanksStep)
        {
            const bool sounding = doorStillSounding(rdram);
            const uint64_t now = runtime->eeScheduler().currentVSyncTick();
            if (sounding && !g_doorHolding)
            {
                g_doorHolding = true;
                g_doorHeldSince = now;
            }
            const uint64_t held = g_doorHolding ? now - g_doorHeldSince : 0u;
            if (sounding && held < g_doorMaxHeldFrames)
            {
                setReturnU64(ctx, 0u);
                ctx->pc = getRegU32(ctx, 31);
                return;
            }
            if (g_doorTrace)
                std::fprintf(stderr, "[door] banks dropped after %llu held frames%s\n", static_cast<unsigned long long>(held), sounding ? ", still sounding" : "");
            g_transition = 0u;
            g_doorHolding = false;
        }
        g_dropBanksStep(rdram, ctx, runtime);
    }

    constexpr uint32_t kSendVoices = 0x002EABD0u; // (driver)
    constexpr uint32_t kDriverVoices = 0x40u;     // 0x20 bytes each, the first word is the request
    constexpr uint32_t kDriverVoiceCount = 0x13E0u;
    constexpr uint32_t kDriverAnswer = 0x13B0u;
    constexpr uint32_t kVoiceStart = 2u;
    constexpr uint32_t kAnswerStepCycles = 14746u; // 50 us
    constexpr int kAnswerSteps = 40;
    PS2Runtime::RecompiledFunction g_sendVoices = nullptr;

    bool voiceWaitsToStart(const uint8_t *rdram, uint32_t driver)
    {
        const uint32_t count = std::min(doorRead32(rdram, driver + kDriverVoiceCount), 48u);
        for (uint32_t voice = 0; voice < count; ++voice)
            if (doorRead32(rdram, driver + kDriverVoices + voice * 0x20u) == kVoiceStart)
                return true;
        return false;
    }

    void sendVoicesThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (ctx->pc == kSendVoices)
        {
            const uint32_t driver = getRegU32(ctx, 4);
            const uint32_t sent = doorRead32(rdram, getRegU32(ctx, 28) - 0x6F74u);
            if (doorRead32(rdram, driver + kDriverAnswer) != sent && voiceWaitsToStart(rdram, driver))
            {
                int steps = 0;
                while (steps < kAnswerSteps && doorRead32(rdram, driver + kDriverAnswer) != sent)
                {
                    ++steps;
                    runtime->eeScheduler().accountCycles(kAnswerStepCycles);
                    uint32_t word;
                    (void)runtime->readIopMemory(0u, &word, sizeof(word)); // brings the IOP's thread up to date
                }
                if (g_doorTrace)
                    std::fprintf(stderr, "[door] voice start waited %d us for the IOP%s\n", steps * 50,
                                 doorRead32(rdram, driver + kDriverAnswer) == sent ? "" : ", no answer");
            }
        }
        g_sendVoices(rdram, ctx, runtime);
    }

    void applyShoDoorSound(PS2Runtime &runtime)
    {
        if (const char *v = std::getenv("SHO_DOOR_SOUND_TRACE"); v && v[0] == '1')
            g_doorTrace = true;
        const char *startWait = std::getenv("SHO_SOUND_START_WAIT");
        g_sendVoices = startWait && startWait[0] == '0' ? nullptr : runtime.lookupFunction(kSendVoices);
        if (g_sendVoices)
            runtime.replaceFunction(kSendVoices, &sendVoicesThunk);
        if (const char *v = std::getenv("SHO_DOOR_SOUND"); v && v[0])
            g_doorMaxHeldFrames = std::strtoull(v, nullptr, 10);
        if (g_doorMaxHeldFrames == 0u)
            return;
        g_dropBanksStep = runtime.lookupFunction(kDropBanksStep);
        g_playTransition = runtime.lookupFunction(kPlayTransition);
        if (!g_dropBanksStep || !g_playTransition)
            return;
        runtime.replaceFunction(kDropBanksStep, &dropBanksStepThunk);
        runtime.replaceFunction(kPlayTransition, &playTransitionThunk);
    }
}

PS2_REGISTER_GAME_OVERRIDE("Silent Hill Origins door sound", "SLUS_217.31", 0x001F61E0u, 0u, applyShoDoorSound)
