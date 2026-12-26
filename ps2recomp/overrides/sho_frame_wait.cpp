// The game waits for the previous frame's display list in a loop that only reads memory (0x22E258 to 0x22E2A0, in the
// function that starts the next list): 32 cycles a turn, until an interrupt handler moves the list's read position. It
// was 15 to 22 % of the game thread's work. The turns that cannot see anything new are taken at once here.
//
// The loop leaves the same registers at every turn and writes nothing, and what it reads only changes in guest code,
// which cannot run before a checkpoint that finds something due. So the turns up to the scheduler's fast limit
// (EeScheduler::m_fastLimitCycle: next deadline, end of the slice, accounting batch, posted events) only move the
// clock, and taking them together leaves it where they would. The turn after them runs as before.
//
//   SHO_FRAME_WAIT_FOLD=0        runs every turn (default 1: the turns are taken at once)
//   SHO_FRAME_WAIT_FOLD=verify   runs every turn and checks the clock and the registers against the prediction
//   SHO_FRAME_WAIT_STATS=1       counts, and the time the game thread waited for the IOP, every 10 s
#include "ps2_runtime.h"
#include "game_overrides.h"
#include "runtime/ee_scheduler.h"
#include "runtime/ps2_wait_stats.h"

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern uint32_t g_ps2xSpinLoopPc;
extern uint64_t g_ps2xSpinLoopLimit;
extern void (*g_ps2xSpinLoopHook)(PS2Runtime *, uint8_t *, R5900Context *, uint32_t, bool);

namespace sho_frame_wait
{
    constexpr uint32_t kLoop = 0x0022E258u, kTurnCycles = 32u;
    constexpr uint32_t kReadPosition = 0x006B3F00u, kEndPosition = 0x006B3F04u, kBusy = 0x006B3EF8u;
    constexpr uint32_t kIdleCallbackFromGp = 0x7C00u;
    enum class Mode { Off, Fold, Verify };

    struct Counts
    {
        uint64_t checkpoints = 0, turns = 0, leaving = 0, callback = 0;
        uint64_t checked = 0, interrupted = 0, wrongClock = 0, wrongState = 0;
    };
    Mode g_mode = Mode::Off;
    bool g_stats = false;
    Counts g_counts;

    struct Prediction
    {
        bool set = false;
        uint64_t cycle = 0, limit = 0;
        alignas(16) R5900Context state;
    };
    Prediction g_prediction;

    uint32_t word(const uint8_t *rdram, uint32_t address)
    {
        uint32_t value;
        std::memcpy(&value, rdram + address, sizeof(value));
        return value;
    }

    bool staysInLoop(const uint8_t *rdram, const R5900Context *ctx)
    {
        const uint32_t callback = getRegU32(ctx, 28) - kIdleCallbackFromGp;
        if (callback > PS2_RAM_SIZE - sizeof(uint32_t) || word(rdram, callback) != 0u)
        {
            ++g_counts.callback;
            return false;
        }
        if (word(rdram, kReadPosition) == word(rdram, kEndPosition) && rdram[kBusy] == 0u)
        {
            ++g_counts.leaving;
            return false;
        }
        return true;
    }

    // The registers differ on the way in; from the end of the first turn on they must not.
    void check(const EeScheduler &scheduler, const R5900Context *ctx, uint32_t charged, uint64_t limitBefore)
    {
        if (!g_prediction.set)
            return;
        g_prediction.set = false;
        ++g_counts.checked;
        if (std::memcmp(&g_prediction.state, ctx, sizeof(*ctx)) != 0 && g_counts.wrongState++ < 8u)
            std::fprintf(stderr, "[frame-wait] DIFFERENT registers\n");
        const uint64_t cycle = scheduler.cycle() - charged;
        if (cycle == g_prediction.cycle)
            return;
        if (limitBefore != g_prediction.limit && cycle < g_prediction.cycle)
            ++g_counts.interrupted;
        else if (g_counts.wrongClock++ < 8u)
            std::fprintf(stderr, "[frame-wait] DIFFERENT clock: %llu, predicted %llu\n", (unsigned long long)cycle, (unsigned long long)g_prediction.cycle);
    }

    void report()
    {
        static auto last = std::chrono::steady_clock::now();
        static uint64_t iop = 0;
        const auto now = std::chrono::steady_clock::now();
        const double seconds = std::chrono::duration<double>(now - last).count();
        if (seconds < 10.0)
            return;
        last = now;
        const uint64_t waited = g_ps2xWaitNs[kPs2xWaitGameForIop].load(std::memory_order_relaxed);
        std::fprintf(stderr, "[frame-wait] mode %d checkpoints %llu turns %llu leaving %llu callback %llu | checked %llu interrupted %llu DIFFERENT clock %llu registers %llu | IOP wait %.3f ms/s, blanks rebased %llu\n",
                     int(g_mode), (unsigned long long)g_counts.checkpoints, (unsigned long long)g_counts.turns, (unsigned long long)g_counts.leaving,
                     (unsigned long long)g_counts.callback, (unsigned long long)g_counts.checked, (unsigned long long)g_counts.interrupted,
                     (unsigned long long)g_counts.wrongClock, (unsigned long long)g_counts.wrongState, double(waited - iop) / 1e6 / seconds,
                     (unsigned long long)g_ps2xVblankRebased.load(std::memory_order_relaxed));
        iop = waited;
    }

    // Called at the loop's checkpoints that were not taken by the fast path, after they were done in full.
    void atCheckpoint(PS2Runtime *runtime, uint8_t *rdram, R5900Context *ctx, uint32_t cycles, bool due)
    {
        EeScheduler &scheduler = *runtime->eeSchedulerPtr();
        ++g_counts.checkpoints;
        if (g_mode == Mode::Verify)
            check(scheduler, ctx, cycles, g_ps2xSpinLoopLimit);
        if (g_stats)
            report();
        if (due || cycles != kTurnCycles || !staysInLoop(rdram, ctx))
            return;
        const uint64_t limit = scheduler.fastLimitCycle(), cycle = scheduler.cycle();
        const uint64_t turns = limit > cycle ? (limit - 1u - cycle) / kTurnCycles : 0u;
        g_counts.turns += turns;
        if (g_mode == Mode::Fold)
            scheduler.takeQuickCheckpoints(turns * kTurnCycles);
        else if (g_mode == Mode::Verify)
        {
            g_prediction.set = true;
            g_prediction.cycle = cycle + turns * kTurnCycles;
            g_prediction.limit = limit;
            std::memcpy(&g_prediction.state, ctx, sizeof(*ctx));
        }
    }

    void apply(PS2Runtime &)
    {
        const char *mode = std::getenv("SHO_FRAME_WAIT_FOLD"), *stats = std::getenv("SHO_FRAME_WAIT_STATS");
        g_mode = mode && mode[0] == '0' ? Mode::Off : mode && mode[0] == 'v' ? Mode::Verify : Mode::Fold;
        g_stats = g_mode == Mode::Verify || (stats && stats[0] == '1');
        if (g_mode == Mode::Off && !g_stats)
            return;
        g_ps2xSpinLoopHook = &atCheckpoint;
        g_ps2xSpinLoopPc = kLoop;
    }
}

PS2_REGISTER_GAME_OVERRIDE("Silent Hill Origins frame wait", "SLUS_217.31", 0x001F61E0u, 0u, sho_frame_wait::apply)
