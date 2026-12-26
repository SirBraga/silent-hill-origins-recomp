// Differential test of ps2recomp/overrides/sho_frame_wait.cpp on the game's own recompiled function: the same waits are
// run turn by turn and with the turns taken at once, and the clock, the registers and what the handlers did must be
// the same at every checkpoint done in full. Handlers, limits, deadlines and the idle callback are pseudo-random.
// The idle callback is never set in the game (SHO_TEST_NO_CALLBACK=1 leaves it out). When it is, it may change what
// the loop reads, and the registers of the turn after it are new: only then may the self-check find other registers.
// From the repository root (R=tools/PS2Recomp/ps2xRuntime), with llvm-mingw's clang++:
//   clang++ -std=gnu++20 -O2 -static -march=x86-64-v2 -ffp-contract=off -DPLATFORM_DESKTOP -I$R/include
//     -I$R/src/lib/Kernel -Itools/PS2Recomp/ps2xIOP/include ps2recomp/diagnostics/sho_frame_wait_test.cpp
//     $R/src/runner/sub_0022E120_0x22e120.cpp -o sho_frame_wait_test && ./sho_frame_wait_test 20000
// SHO_TEST_INJECT=1 makes the folded side take one turn too many, to see that it is reported.
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <csetjmp>
#include <cstdio>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
#define private public
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#undef private
#include "game_overrides.h"
#undef PS2_REGISTER_GAME_OVERRIDE
#define PS2_REGISTER_GAME_OVERRIDE(...)
#ifndef FRAME_WAIT_SOURCE
#define FRAME_WAIT_SOURCE "../overrides/sho_frame_wait.cpp"
#endif
#include FRAME_WAIT_SOURCE

uint32_t g_ps2xSpinLoopPc = 0u;
uint64_t g_ps2xSpinLoopLimit = 0u;
void (*g_ps2xSpinLoopHook)(PS2Runtime *, uint8_t *, R5900Context *, uint32_t, bool) = nullptr;
std::atomic<uint64_t> g_ps2xWaitNs[kPs2xWaitKinds], g_ps2xVblankRebased;
extern const uint32_t g_ps2RecompiledFunctionTableBase = 0x100000u;
extern const uint32_t g_ps2RecompiledFunctionTableEnd = 0x329f24u;
extern const uint32_t g_ps2RecompiledFunctionTableSlotCount = 567241u;
PS2Runtime::RecompiledFunction g_ps2RecompiledFunctionTable[567241u] = {};
uint64_t g_ps2xGuestTransferSequence = 0;
const bool g_ps2xDirectCallInline = true;
void sub_0022E120_0x22e120(uint8_t *__restrict, R5900Context *__restrict, PS2Runtime *);

namespace
{
    struct Rng
    {
        uint64_t s;
        uint64_t next() { s += 0x9E3779B97F4A7C15ull; uint64_t z = s; z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull; z = (z ^ (z >> 27)) * 0x94D049BB133111EBull; return z ^ (z >> 31); }
        uint32_t below(uint32_t n) { return uint32_t(next() % n); }
    } g_rng{1};
    struct Seen
    {
        uint64_t cycle, limit;
        char kind;
        R5900Context state;
    };
    std::vector<Seen> g_seen;
    std::jmp_buf g_out;
    bool g_inject = false, g_callbacks = true;

    void see(PS2Runtime *runtime, const R5900Context *ctx, char kind)
    {
        g_seen.emplace_back();
        std::memset(&g_seen.back(), 0, sizeof(Seen));
        g_seen.back().cycle = runtime->m_eeScheduler->m_eeCycle;
        g_seen.back().limit = runtime->m_eeScheduler->m_fastLimitCycle;
        g_seen.back().kind = kind;
        std::memcpy(&g_seen.back().state, ctx, sizeof(*ctx));
        if (g_seen.size() > 400)
            std::longjmp(g_out, 1);
    }
    void put(uint8_t *rdram, uint32_t a, uint32_t v) { std::memcpy(rdram + a, &v, 4); }
    // The handler's part: moves the read position, the busy byte or the callback.
    void interrupt(uint8_t *rdram, uint32_t gp)
    {
        switch (g_rng.below(6))
        {
        case 0: put(rdram, 0x6B3F00u, 0x500000u + 8u * g_rng.below(3)); break;
        case 1: put(rdram, 0x6B3F04u, 0x500000u + 8u * g_rng.below(3)); break;
        case 2: rdram[0x6B3EF8u] = uint8_t(g_rng.below(3)); break;
        case 3: put(rdram, gp - 0x7C00u, g_rng.below(4) == 0 && g_callbacks ? 0x00200000u : 0u); break;
        default: break;
        }
    }
}

// As accountCharged() and refreshFastLimit(): the clock moves, and a new limit comes, at times one that is already
// behind or that lets no turn through.
bool PS2Runtime::eeCheckpointDue(uint32_t cycles) noexcept
{
    m_eeScheduler->m_eeCycle += cycles;
    const uint64_t cycle = m_eeScheduler->m_eeCycle;
    const uint32_t how = g_rng.below(10);
    m_eeScheduler->m_fastLimitCycle = how == 0 ? 0u : how == 1 ? cycle : how == 2 ? cycle - g_rng.below(100) : cycle + g_rng.below(how == 3 ? 70 : 1100);
    return g_rng.below(9) == 0;
}
bool ps2xEeCheckpointSlow(PS2Runtime *runtime, uint8_t *rdram, R5900Context *ctx, uint32_t cycles) noexcept
{
    see(runtime, ctx, 'c');
    const bool spinning = g_ps2xSpinLoopHook != nullptr && ctx->pc == g_ps2xSpinLoopPc;
    if (spinning)
        g_ps2xSpinLoopLimit = runtime->eeSchedulerPtr()->fastLimitCycle();
    const bool due = runtime->eeCheckpointDue(cycles);
    if (spinning)
    {
        const uint64_t before = runtime->m_eeScheduler->m_eeCycle;
        g_ps2xSpinLoopHook(runtime, rdram, ctx, cycles, due);
        if (g_inject && runtime->m_eeScheduler->m_eeCycle != before)
            runtime->m_eeScheduler->m_eeCycle += 32u;
    }
    return due;
}
bool PS2Runtime::dispatchGuestBranch(uint8_t *rdram, R5900Context *ctx, uint32_t target, uint32_t, uint32_t next, GuestBranchKind, const char *)
{
    see(this, ctx, 'd');
    if (target != 0x00200000u)
        std::longjmp(g_out, 2); // past the loop
    interrupt(rdram, getRegU32(ctx, 28));
    ctx->pc = next;
    return true;
}
bool EeScheduler::checkpointDueCharged(uint64_t) noexcept { std::abort(); }
uint32_t PS2Runtime::Load32(uint8_t *, R5900Context *, uint32_t) { std::abort(); }
void PS2Runtime::Store32(uint8_t *, R5900Context *, uint32_t, uint32_t) { std::abort(); }
#define NOT_REACHED(bits, type)                                                                      \
    type ps2xSlowRead##bits(uint8_t *, R5900Context *, PS2Runtime *, uint32_t, uint32_t, uint32_t) { std::abort(); } \
    void ps2xSlowWrite##bits(uint8_t *, R5900Context *, PS2Runtime *, uint32_t, type, uint32_t, uint32_t) { std::abort(); }
NOT_REACHED(8, uint8_t)
NOT_REACHED(16, uint16_t)
NOT_REACHED(32, uint32_t)
NOT_REACHED(64, uint64_t)
NOT_REACHED(128, __m128i)

int main(int argc, char **argv)
{
    const uint32_t waits = argc > 1 ? uint32_t(std::atoi(argv[1])) : 200000u;
    g_callbacks = std::getenv("SHO_TEST_NO_CALLBACK") == nullptr;
    const bool inject = std::getenv("SHO_TEST_INJECT") != nullptr;
    uint8_t *rdram = (uint8_t *)calloc(1, PS2_RAM_SIZE + 64);
    PS2Runtime *runtime = (PS2Runtime *)calloc(1, sizeof(PS2Runtime) + 64);
    EeScheduler *scheduler = (EeScheduler *)calloc(1, sizeof(EeScheduler) + 64);
    std::memcpy((void *)&runtime->m_eeScheduler, &scheduler, sizeof(scheduler));
    scheduler->m_cycleScaleQ8 = 256u;
    static R5900Context context;
    uint64_t different = 0, checkpoints = 0, left = 0, folded = 0;
    for (uint32_t w = 0; w < waits; ++w)
    {
        std::vector<Seen> first;
        // 0: turn by turn; 1: folded; 2: the check that runs in the game, which must find nothing
        for (int side = 0; side < 3; ++side)
        {
            g_rng.s = w * 3ull + 1u;
            g_seen.clear();
            uint64_t *words = (uint64_t *)&context;
            std::memset(&context, 0, sizeof(context));
            for (int i = 2; i < 64; ++i)
                words[i] = g_rng.next();
            const uint32_t gp = 0x00340000u + 16u * g_rng.below(1000);
            SET_GPR_S32(&context, 28, int32_t(gp));
            SET_GPR_S32(&context, 29, 0x01F00000);
            SET_GPR_S32(&context, 17, 0x006B3EC0); // set before the loop
            context.pc = 0x22E258u;
            std::memset(rdram + 0x6B3E00u, 0, 0x400u); // also what the code after the loop writes
            put(rdram, 0x6B3F00u, 0x500000u);
            put(rdram, 0x6B3F04u, 0x500008u);
            rdram[0x6B3EF8u] = 0;
            put(rdram, gp - 0x7C00u, g_rng.below(8) == 0 && g_callbacks ? 0x00200000u : 0u);
            scheduler->m_eeCycle = 1000000u + g_rng.below(5000);
            scheduler->m_fastLimitCycle = scheduler->m_eeCycle + g_rng.below(1024);
            sho_frame_wait::g_mode = side == 1 ? sho_frame_wait::Mode::Fold : sho_frame_wait::Mode::Verify;
            sho_frame_wait::g_prediction.set = false;
            g_ps2xSpinLoopPc = sho_frame_wait::kLoop;
            g_ps2xSpinLoopHook = side == 0 ? nullptr : &sho_frame_wait::atCheckpoint;
            g_inject = inject && side == 1 && w % 2;
            const uint64_t turnsBefore = sho_frame_wait::g_counts.turns;
            const int out = setjmp(g_out);
            if (out == 0)
                for (;;)
                {
                    sub_0022E120_0x22e120(rdram, &context, runtime);
                    interrupt(rdram, gp); // it returned: something was due
                }
            if (side == 0)
            {
                first = g_seen;
                checkpoints += g_seen.size();
                left += out == 2;
                continue;
            }
            if (side == 1)
                folded += sho_frame_wait::g_counts.turns - turnsBefore;
            if (g_seen.size() != first.size() || std::memcmp(g_seen.data(), first.data(), first.size() * sizeof(Seen)) != 0)
                if (different++ < 5)
                    std::printf("DIFF wait %u side %d (%zu and %zu checkpoints)\n", w, side, first.size(), g_seen.size());
        }
    }
    const auto &c = sho_frame_wait::g_counts;
    std::printf("%u waits (%llu left the loop), %llu full checkpoints, %llu turns folded, callback set at %llu: %llu different; self-check: %llu checked, %llu clock, %llu registers, %llu interrupted\n",
                waits, (unsigned long long)left, (unsigned long long)checkpoints, (unsigned long long)folded, (unsigned long long)c.callback, (unsigned long long)different,
                (unsigned long long)c.checked, (unsigned long long)c.wrongClock, (unsigned long long)c.wrongState, (unsigned long long)c.interrupted);
    return different != 0 || folded == 0 || c.checked == 0 || c.wrongClock != 0 || (!g_callbacks && c.wrongState != 0);
}
