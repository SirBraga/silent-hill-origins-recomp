#include "ps2_wait.h"
#include "runtime/ee_scheduler.h"
#include "EeHitchLog.h"
#include "ps2_thread_cpu.h"

#include "ps2_log.h"
#include "ps2_runtime_macros.h"

#include <algorithm>
#include <cassert>
#include <cstring>
#include <cstdlib>
#include "runtime/ps2_wait_stats.h"
#include <cstdio>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <atomic>
#include <chrono>
#include <cmath>
#if defined(__APPLE__)
#include <CoreVideo/CoreVideo.h>
#include <mach/mach_time.h>
#endif

uint32_t ps2xVblankHz() noexcept;

namespace
{
    bool interruptInvocationActive(const GuestThread *thread)
    {
        return thread != nullptr && !thread->invocations.empty() &&
               thread->invocations.back().kind == GuestInvocationKind::Interrupt;
    }

    constexpr int KE_OK = 0;
    constexpr int KE_ERROR = -1;
    constexpr int KE_ILLEGAL_PRIORITY = -403;
    constexpr int KE_ILLEGAL_THID = -406;
    constexpr int KE_UNKNOWN_THID = -407;
    constexpr int KE_UNKNOWN_SEMID = -408;
    constexpr int KE_UNKNOWN_EVFID = -409;
    constexpr int KE_DORMANT = -413;
    constexpr int KE_NOT_DORMANT = -414;
    constexpr int KE_NOT_SUSPEND = -415;
    constexpr int KE_NOT_WAIT = -416;
    constexpr int KE_RELEASE_WAIT = -418;
    constexpr int KE_SEMA_ZERO = -419;
    constexpr int KE_SEMA_OVF = -420;
    constexpr int KE_EVF_COND = -421;
    constexpr int KE_WAIT_DELETE = -425;

    constexpr uint32_t WEF_OR = 0x01u;
    constexpr uint32_t WEF_CLEAR = 0x10u;
    constexpr uint32_t WEF_CLEAR_ALL = 0x20u;
    // Vertical blanks per second. The console has 60; PS2X_VBLANK_HZ=120 doubles them, for a game whose logic measures
    // the frame length and shows one frame per blank: it then draws 120 real frames a second at its normal speed.
    // The rate goes back to the console's while ps2xConsoleBlanksFor() asks for it, so the length of a blank and the
    // console's fields it is worth (in 1/2^32) are those of the one under way. Only the EE thread touches them.
    uint32_t g_blankHz = 0u;
    uint64_t g_blankMicroseconds = 16667u, g_fieldsQ32 = 0u, g_consoleBlanksRequest = 0u, g_consoleBlanksUntil = 0u;
    uint64_t g_blankFieldsQ32 = 1ull << 32u;
    // The picture may be this far behind before the game waits, or the queue would fill. A frame alone takes over 10 ms from the
    // game's thread to the GPU in the heavy rooms, with nobody late, so 10 ms held the game back for nothing. A longer queue
    // also keeps a GPU at its limit full, and Windows then takes it away for the other programs: the renderer lowers its
    // resolution before that (auto_scale.h). PS2X_PICTURE_BEHIND_MS=<ms> changes it.
    const uint64_t kPictureBehindNs = [] { const char *v = std::getenv("PS2X_PICTURE_BEHIND_MS"); return uint64_t(v ? std::clamp(std::atoi(v), 2, 100) : 20) * 1000000u; }();
    // Above 60 a blank this much late (in eighths of a period) still keeps the phase of the ones before it: the next one comes
    // sooner and no frame is lost. Half a period, as at 60, is 3 ms at 165: every small delay of the PC cost a frame.
    // PS2X_VBLANK_SLACK=<eighths> changes it.
    int64_t latePeriodEighths()
    {
        static const int64_t value = [] { const char *v = std::getenv("PS2X_VBLANK_SLACK"); return v ? std::clamp(std::atoi(v), 4, 32) : 16; }();
        return value;
    }
    uint64_t g_blankWaitNs = 0u, g_blankLostNs = 0u; // since the last [vblank] line (PS2X_EE_HITCH_LOG)
    uint32_t g_blankWaits = 0u, g_blankLosses = 0u, g_blankCount = 0u;
    constexpr auto kLongestPictureWait = std::chrono::milliseconds(50);
    constexpr uint64_t kMaxLongerBlankMicroseconds = 100000u; // a longer stop is not a slow stretch

    void setBlankRate(uint32_t hz)
    {
        g_blankHz = hz;
        g_blankMicroseconds = hz > 60u ? (1000000u + hz / 2u) / hz : 16667u;
        g_blankFieldsQ32 = (60ull << 32u) / hz;
    }
    std::chrono::microseconds blankPeriod() { return std::chrono::microseconds(g_blankMicroseconds); }

    // The vertical blank follows the real screen when it can. A timer of our own at 60 Hz and a screen at 60 or
    // 120 Hz drift against each other, and every so often a frame lands on the wrong refresh (shown twice, or late).
    // The display link reports when the next refresh happens and how long one lasts; the next blank is then placed
    // a whole number of refreshes after this one (two on a 120 Hz screen), on the screen's own grid.
    // Only when that comes within 1 % of 60 Hz: on any other screen the timer stays, or the game would change speed.
    // PS2X_VBLANK_DISPLAY_SYNC=0 keeps the timer.
    std::atomic<int64_t> g_displayRefreshNs{0}, g_displayPeriodNs{0}, g_displaySeenNs{0};

    int64_t steadyNowNs()
    {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

#if defined(__APPLE__)
    CVReturn displayLinkTick(CVDisplayLinkRef, const CVTimeStamp *, const CVTimeStamp *output, CVOptionFlags, CVOptionFlags *, void *)
    {
        static mach_timebase_info_data_t timebase = [] { mach_timebase_info_data_t t{}; mach_timebase_info(&t); return t; }();
        const int64_t now = steadyNowNs();
        const int64_t ahead = (int64_t(output->hostTime) - int64_t(mach_absolute_time())) * int64_t(timebase.numer) / int64_t(timebase.denom);
        if (output->videoTimeScale != 0 && output->videoRefreshPeriod != 0)
            g_displayPeriodNs.store(int64_t(1e9 * double(output->videoRefreshPeriod) / double(output->videoTimeScale)), std::memory_order_relaxed);
        g_displayRefreshNs.store(now + ahead, std::memory_order_relaxed);
        g_displaySeenNs.store(now, std::memory_order_relaxed);
        return kCVReturnSuccess;
    }
#endif

    void startDisplayClock()
    {
        static const bool started = []
        {
            const char *value = std::getenv("PS2X_VBLANK_DISPLAY_SYNC");
            if (value && value[0] == '0')
                return false;
#if defined(__APPLE__)
            CVDisplayLinkRef link = nullptr;
            if (CVDisplayLinkCreateWithActiveCGDisplays(&link) != kCVReturnSuccess || !link)
                return false;
            CVDisplayLinkSetOutputCallback(link, &displayLinkTick, nullptr);
            return CVDisplayLinkStart(link) == kCVReturnSuccess;
#else
            return false;
#endif
        }();
        (void)started;
    }

    // Host time of the blank after the one at `previous`.
    std::chrono::steady_clock::time_point nextBlankAfter(std::chrono::steady_clock::time_point previous)
    {
        startDisplayClock();
        const int64_t period = g_displayPeriodNs.load(std::memory_order_relaxed), refresh = g_displayRefreshNs.load(std::memory_order_relaxed);
        const int64_t wanted = std::chrono::duration_cast<std::chrono::nanoseconds>(blankPeriod()).count();
        const int64_t steps = period > 0 ? int64_t(std::llround(double(wanted) / double(period))) : 0;
        if (steps < 1 || std::llabs(steps * period - wanted) * 100 > wanted || steadyNowNs() - g_displaySeenNs.load(std::memory_order_relaxed) > 500000000ll)
            return previous + blankPeriod(); // no screen clock, or not a multiple of the blank rate
        static bool announced = false;
        if (!announced)
        {
            announced = true;
            std::fprintf(stderr, "[vblank] following the screen: refresh every %.3f ms, one blank per %lld refresh(es)\n", double(period) / 1e6, static_cast<long long>(steps));
        }
        const int64_t before = std::chrono::duration_cast<std::chrono::nanoseconds>(previous.time_since_epoch()).count();
        int64_t next = before + steps * period;
        const int64_t phase = ((next - refresh) % period + period) % period; // distance past the refresh grid
        next -= phase;
        if (phase * 2 > period)
            next += period;
        return std::chrono::steady_clock::time_point(std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::nanoseconds(next)));
    }
    // Time dropped after a slow stretch (processDueDeadlines) is lost to the game but not to the IOP, which on the console
    // runs on its own: without it the sound came out slower than real time and was cut whenever the game was. It is
    // limited because a long stop is not a slow stretch. PS2X_IOP_REAL_TIME=1 turns it on.
    const bool kIopKeepsRealTime = []
    {
        const char *value = std::getenv("PS2X_IOP_REAL_TIME");
        return value && value[0] == '1';
    }();
    constexpr auto kMaxIopCredit = std::chrono::milliseconds(100);

    // PS2X_EE_IDLE_SLICE_US=<us>: how long an idle EE sleeps before it gives the time that went by to the timers and the
    // IOP; 0 (default) sleeps to the deadline. The IOP only runs on the cycles the EE accounts, so slices of 1000 answer
    // its requests up to a blank earlier. Start-up loads ~5 % faster, no gain measured at the doors.
    const auto kIdleSlice = []
    {
        const char *value = std::getenv("PS2X_EE_IDLE_SLICE_US");
        return std::chrono::microseconds(value ? std::max(0l, std::strtol(value, nullptr, 10)) : 0l);
    }();

    // PS2X_EE_HITCH_LOG (EeHitchLog.h). Only the EE thread touches this state.
    struct HitchTotals
    {
        uint64_t idle = 0, pace = 0, vif1 = 0, iop = 0, sifs = 0, sifNs = 0, reads = 0, bytes = 0, readNs = 0;
    };
    HitchTotals g_hitch;
    const uint64_t g_hitchStart = ps2x_hitch::nowNs();
    std::map<std::pair<int, int>, uint64_t> g_hitchIdle; // the main thread's wait (reason, object) -> ns
    std::map<std::pair<uint32_t, uint32_t>, uint32_t> g_hitchCode; // guest (pc, ra) at the blanks since the last new frame -> blanks

    HitchTotals hitchTotals()
    {
        HitchTotals t = g_hitch;
        t.vif1 = g_ps2xWaitNs[kPs2xWaitGameForVif1Room].load(std::memory_order_relaxed) + g_ps2xWaitNs[kPs2xWaitGameForVif1Done].load(std::memory_order_relaxed);
        t.iop = g_ps2xWaitNs[kPs2xWaitGameForIop].load(std::memory_order_relaxed);
        t.sifs = ps2x_hitch::sifCount.load(std::memory_order_relaxed);
        t.sifNs = ps2x_hitch::sifNs.load(std::memory_order_relaxed);
        t.reads = ps2x_hitch::discReads.load(std::memory_order_relaxed);
        t.bytes = ps2x_hitch::discBytes.load(std::memory_order_relaxed);
        t.readNs = ps2x_hitch::discNs.load(std::memory_order_relaxed);
        return t;
    }

    void hitchPrint(const char *title, uint64_t ns, const HitchTotals &from, const HitchTotals &to, const std::map<std::pair<int, int>, uint64_t> &idleFrom)
    {
        const auto ms = [](uint64_t value) { return double(value) * 1e-6; };
        const uint64_t waited = (to.idle - from.idle) + (to.pace - from.pace) + (to.vif1 - from.vif1) + (to.iop - from.iop);
        const uint64_t sifs = to.sifs - from.sifs;
        std::string waits;
        for (const auto &[key, total] : g_hitchIdle)
        {
            const auto before = idleFrom.find(key);
            const uint64_t spent = total - (before == idleFrom.end() ? 0u : before->second);
            if (spent < 1000000u)
                continue;
            char one[48];
            std::snprintf(one, sizeof one, " %d:%d=%.0f", key.first, key.second, ms(spent));
            waits += one;
        }
        std::fprintf(stderr, "[ee-hitch] t=%.2f %s %.1f ms: work %.1f, idle %.1f (main wait reason:id%s), pace %.1f, vif1 %.1f, iop %.1f | sif %llu, queued %.2f ms mean | disc %llu reads, %.0f KB, %.1f ms\n",
                     ms(ps2x_hitch::nowNs() - g_hitchStart) * 1e-3, title, ms(ns), ms(ns > waited ? ns - waited : 0u), ms(to.idle - from.idle), waits.c_str(), ms(to.pace - from.pace), ms(to.vif1 - from.vif1),
                     ms(to.iop - from.iop), static_cast<unsigned long long>(sifs), sifs ? ms(to.sifNs - from.sifNs) / double(sifs) : 0.0,
                     static_cast<unsigned long long>(to.reads - from.reads), double(to.bytes - from.bytes) / 1024.0, ms(to.readNs - from.readNs));
    }

    void hitchPrintCode()
    {
        std::vector<std::pair<uint32_t, std::pair<uint32_t, uint32_t>>> top;
        for (const auto &[at, blanks] : g_hitchCode)
            top.push_back({blanks, at});
        std::sort(top.rbegin(), top.rend());
        std::fprintf(stderr, "[ee-hitch]   game code at the blanks (pc/ra x blanks):");
        for (size_t i = 0; i < std::min<size_t>(top.size(), 8u); ++i)
            std::fprintf(stderr, " %x/%x x%u", top[i].second.first, top[i].second.second, top[i].first);
        std::fprintf(stderr, "\n");
    }

    // At every vertical blank, with the guest code it interrupted (0 when every thread was asleep).
    void hitchCheck(uint32_t pc, uint32_t ra)
    {
        // PS2X_EE_STALL_LOG=<ms>: also where every thread is once no blank came for that long.
        static const bool watching = []
        {
            const char *value = std::getenv("PS2X_EE_STALL_LOG");
            if (value && std::atof(value) > 0.0)
                ps2x_thread_cpu::watchStalls(g_ps2xVblanks, std::atof(value));
            return value != nullptr;
        }();
        (void)watching;
        ++g_hitchCode[{pc, ra}];
        struct Mark
        {
            uint64_t at = 0;
            HitchTotals totals;
            std::map<std::pair<int, int>, uint64_t> idle;
            std::vector<uint64_t> ran;
            uint64_t gsRoom = 0;
        };
        static Mark frame, period;
        static uint64_t flips = 0;
        const uint64_t now = ps2x_hitch::nowNs(), flipsNow = g_ps2xDisplayFlips.load(std::memory_order_relaxed);
        const HitchTotals totals = hitchTotals();
        const uint64_t gsRoom = g_ps2xWaitNs[kPs2xWaitVu1ForGsRoom].load(std::memory_order_relaxed);
        if (flipsNow != flips)
        {
            if (frame.at != 0u && double(now - frame.at) * 1e-6 > ps2x_hitch::thresholdMs())
            {
                hitchPrint("no new frame for", now - frame.at, frame.totals, totals, frame.idle);
                hitchPrintCode();
                const uint64_t fed = g_ps2xGsFeedOldestNs.load(std::memory_order_relaxed);
                const auto gpuWork = g_ps2xGpuOldestWork.load(std::memory_order_acquire);
                std::fprintf(stderr, "[ee-hitch]   ran (ms):%s | VU1 waited for the GS %.1f ms; oldest work now: GS %.1f ms, GPU %.1f ms\n",
                             ps2x_thread_cpu::ranBetween(frame.ran, ps2x_thread_cpu::ranNs()).c_str(), double(gsRoom - frame.gsRoom) * 1e-6,
                             fed && fed < now ? double(now - fed) * 1e-6 : 0.0, gpuWork ? double(gpuWork()) * 1e-6 : 0.0);
            }
            g_hitchCode.clear();
            flips = flipsNow;
            frame = {now, totals, g_hitchIdle, ps2x_thread_cpu::ranNs(), gsRoom};
        }
        if (now - period.at >= 2000000000u)
        {
            if (period.at != 0u && totals.reads != period.totals.reads)
                hitchPrint("disc busy, last", now - period.at, period.totals, totals, period.idle);
            period = {now, totals, g_hitchIdle, {}, 0u};
        }
    }

    constexpr auto kVBlankDuration = std::chrono::microseconds(500);
    constexpr uint64_t kAlarmTickMicroseconds = 64u;
    constexpr uint32_t kDebugPublishDispatchInterval = 4096u;

    constexpr uint64_t microsecondsToEeCycles(uint64_t microseconds)
    {
        return (microseconds * EeScheduler::kEeClockHz + 999999ull) / 1000000ull;
    }

    std::chrono::nanoseconds eeCyclesToHostDuration(uint64_t cycles)
    {
        constexpr uint64_t kNanosecondsPerSecond = 1000000000ull;
        const uint64_t wholeSeconds = cycles / EeScheduler::kEeClockHz;
        const uint64_t remainingCycles = cycles % EeScheduler::kEeClockHz;
        const uint64_t remainingNanoseconds = (remainingCycles * kNanosecondsPerSecond + EeScheduler::kEeClockHz - 1u) / EeScheduler::kEeClockHz;
        return std::chrono::seconds(wholeSeconds) + std::chrono::nanoseconds(remainingNanoseconds);
    }

    // PS2X_EE_SPEED=<1..16> (default 4; 1 is the console): how many times faster than the console's processor the game's code runs. The generated code
    // charges what each instruction took there, and the blanks wait for the clock those charges move, so at 1 a load that
    // kept the console busy for five blanks takes five here too, most of them asleep (Silent Hill Origins' doors: 85 to
    // 100 ms without a new frame for 10 ms of work; 33 ms at 2, one late frame at 4, no better at 8). m_eeCycle counts cycles of the
    // faster processor; everything that measures time (blanks, alarms, EE timers, the IOP) keeps the console's rate.
    const uint64_t kEeSpeed = []
    {
        const char *value = std::getenv("PS2X_EE_SPEED");
        const unsigned long speed = value ? std::strtoul(value, nullptr, 10) : 4ul;
        return static_cast<uint64_t>(std::clamp(speed, 1ul, 16ul));
    }();
    uint64_t blankPeriodCycles() { return microsecondsToEeCycles(g_blankMicroseconds) * kEeSpeed; }
    const uint64_t kVBlankDurationCycles = microsecondsToEeCycles(500u) * kEeSpeed;
    const uint64_t kAlarmTickCycles = microsecondsToEeCycles(kAlarmTickMicroseconds) * kEeSpeed;
    const uint64_t kTimeSliceCycles = EeScheduler::kDefaultTimeSliceCycles * kEeSpeed;

    // The console's speed for a while (ps2xEeConsoleSpeedFor): up to g_consoleSpeedUntil the clock is charged kEeSpeed
    // times the work done, batch by batch. Only the EE thread touches this state.
    uint64_t g_consoleSpeedUntil = 0u, g_consoleSpeedRequest = 0u, g_accountedWork = 0u;

    template <typename Map>
    int allocatePositiveId(int &nextId, const Map &objects)
    {
        const int first = std::max(1, nextId);
        int candidate = first;
        do
        {
            if (!objects.contains(candidate))
            {
                nextId = (candidate == std::numeric_limits<int>::max()) ? 1 : candidate + 1;
                return candidate;
            }
            candidate = (candidate == std::numeric_limits<int>::max()) ? 1 : candidate + 1;
        } while (candidate != first);
        return 0;
    }
}

// Vertical blanks per second: 60, or PS2X_VBLANK_HZ. For clocks that count blanks but mean the console's fields.
uint32_t ps2xVblankHz() noexcept
{
    static const uint32_t rate = [] // read here: other files' constants may ask before this file's are set
    {
        const char *value = std::getenv("PS2X_VBLANK_HZ");
        const long hz = value ? std::strtol(value, nullptr, 10) : 60;
        return hz > 60 && hz <= 240 ? static_cast<uint32_t>(hz) : 60u;
    }();
    return rate;
}

// The game's code runs at the console's speed for the next `microseconds` of its time (PS2X_EE_SPEED otherwise). For code
// that asks the IOP the same thing over and over: every request runs the IOP ahead of the EE's clock, and a faster EE
// fits more of them in a blank than the IOP can pay back.
void ps2xEeConsoleSpeedFor(uint64_t microseconds)
{
    g_consoleSpeedRequest = std::max(g_consoleSpeedRequest, microsecondsToEeCycles(microseconds) * kEeSpeed);
}

// Sixty blanks a second for the next `microseconds`, whatever PS2X_VBLANK_HZ says: for the parts of a game that count
// blanks (its movie player shows a picture every second one) or do something at each (asking for the memory card).
void ps2xConsoleBlanksFor(uint64_t microseconds)
{
    if (ps2xVblankHz() != 60u)
        g_consoleBlanksRequest = std::max(g_consoleBlanksRequest, microsecondsToEeCycles(microseconds) * kEeSpeed);
}

// The time in the console's fields, 60 a second, in 1/2^32; and the blanks to wait, at today's rate, for that many.
uint64_t ps2xFieldsQ32() noexcept { return g_fieldsQ32; }
uint64_t ps2xBlanksForFieldsQ32(uint64_t fieldsQ32) noexcept
{
    const uint64_t step = (60ull << 32u) / g_blankHz;
    return (fieldsQ32 + step - 1u) / step;
}

EeScheduler::EeScheduler(PS2Runtime &runtime)
    : m_runtime(runtime)
{
}

EeScheduler::~EeScheduler()
{
    requestStop();
}

void EeScheduler::reset(uint8_t *rdram, const R5900Context &mainContext)
{
    m_executorThread = std::this_thread::get_id();
    m_rdram = rdram;
    m_readyQueues = {};
    m_threads.clear();
    m_semaphores.clear();
    m_eventFlags.clear();
    m_alarms.clear();
    m_intcHandlers.clear();
    m_dmacHandlers.clear();
    m_nextThreadId = kFirstThreadId;
    m_nextInvocationThreadId = -1;
    m_nextSemaphoreId = 1;
    m_nextEventFlagId = 1;
    m_nextAlarmId = 1;
    m_nextIntcHandlerId = 1;
    m_nextDmacHandlerId = 1;
    m_intcHeadOrder = 0;
    m_intcTailOrder = 1000;
    m_dmacHeadOrder = 0;
    m_dmacTailOrder = 1000;
    m_enabledIntcMask = 0xFFFFFFFFu;
    m_enabledDmacMask = 0xFFFFFFFFu;
    m_currentThreadId = 0;
    m_rescheduleRequested = false;
    m_timeSliceExpired = false;
    m_insideInterrupt = false;
    m_pendingEeTimerInterrupts = 0u;
    m_eeCycle = 0u;
    m_idleCycles = 0u;
    m_accountedCycle = 0u;
    g_consoleSpeedUntil = g_consoleSpeedRequest = g_accountedWork = 0u;
    m_sliceEndCycle = kTimeSliceCycles;
    invalidateFastLimit();
    m_stopRequested.store(false, std::memory_order_release);
    invalidateFastLimit();
    m_checkpointPending.store(false, std::memory_order_release);
    invalidateFastLimit();
    m_debugPublishCountdown = 0u;
    {
        std::lock_guard lock(m_eventMutex);
        m_events.clear();
        m_deadlines.clear();
        m_pendingInvocations.clear();
    }
    m_eventSequence = 0;
    m_invocationSequence = 0;
    m_vsyncTick = 0;
    m_vsyncFlagAddress = 0;
    m_vsyncTickAddress = 0;
    m_gsVSyncCallback = 0;
    m_gsVSyncCallbackGp = 0;
    m_gsVSyncCallbackSp = 0;
    m_runtime.memory().gs().vsyncTick.store(0u, std::memory_order_release);
    m_runtime.memory().resetEeTimers();

    GuestThread main{};
    main.id = kMainThreadId;
    main.context = mainContext;
    main.entry = mainContext.pc;
    // $sp is live execution state, not the stable initial stack descriptor
    // returned by ReferThreadStatus. SetupThread records that metadata.
    main.stack = 0u;
    main.gp = getRegU32(&mainContext, 28);
    main.initialPriority = 0;
    main.currentPriority = 0;
    main.status = EeThreadStatus::Ready;
    m_threads.emplace(main.id, std::move(main));
    m_readyQueues[0].push_back(kMainThreadId);
    g_fieldsQ32 = g_consoleBlanksRequest = g_consoleBlanksUntil = 0u;
    setBlankRate(ps2xVblankHz());
    scheduleEvent(m_eeCycle + blankPeriodCycles(),
                  std::chrono::steady_clock::now() + blankPeriod(),
                  EeEvent{EeEventType::VBlankStart, 0, 0});
    publishSnapshot();
}

void EeScheduler::run()
{
    assertExecutor();
    m_running.store(true, std::memory_order_release);

    while (!m_stopRequested.load(std::memory_order_acquire))
    {
        processPendingEvents();
        if (m_stopRequested.load(std::memory_order_acquire))
        {
            break;
        }

        if (m_currentThreadId == 0)
        {
            GuestThread *next = selectReady();
            if (!next && m_pendingInvocations.empty())
            {
                copyMainContextToRuntime();
                publishIdleDebugContext();
                publishSnapshot();
                waitForEvent();
                continue;
            }
            if (next)
            {
                makeRunning(*next);
            }
            else
            {
                GuestThread *owner = &acquireInvocationThread();
                GuestInvocation invocation = std::move(m_pendingInvocations.front());
                m_pendingInvocations.pop_front();
                owner->status = EeThreadStatus::Running;
                m_currentThreadId = owner->id;
                renewTimeSlice();
                if (getRegU32(&invocation.context, 29) == 0u)
                {
                    SET_GPR_U32(&invocation.context, 29, invocationStackTop());
                }
                owner->invocations.push_back(std::move(invocation));
            }
        }

        GuestThread *running = currentThread();
        assert(running != nullptr);
        if (running->resumeCompletion)
        {
            auto completion = std::move(running->resumeCompletion);
            running->resumeCompletion = {};
            try
            {
                completion(running->activeContext());
            }
            catch (const EeDispatcherTransfer &)
            {
            }
            if (m_currentThreadId == 0)
            {
                continue;
            }
        }
        R5900Context &context = running->activeContext();
        if (m_debugPublishCountdown == 0u)
        {
            copyMainContextToRuntime();
            publishSnapshot();
            m_debugPublishCountdown = kDebugPublishDispatchInterval - 1u;
        }
        else
        {
            --m_debugPublishCountdown;
        }

        publishDebugContext(context);

        if (context.pc == 0u)
        {
            if (!running->invocations.empty())
            {
                GuestInvocation completed = std::move(running->invocations.back());
                running->invocations.pop_back();
                if (completed.onComplete)
                {
                    try
                    {
                        completed.onComplete(completed.context, running->activeContext());
                    }
                    catch (const EeDispatcherTransfer &)
                    {
                    }
                }
                continue;
            }
            makeDormant(*running);
            m_currentThreadId = 0;
            copyMainContextToRuntime();
            publishIdleDebugContext();
            publishSnapshot();
            continue;
        }

        if (!m_pendingInvocations.empty() && running->invocations.empty())
        {
            GuestInvocation invocation = std::move(m_pendingInvocations.front());
            m_pendingInvocations.pop_front();
            if (getRegU32(&invocation.context, 29) == 0u)
            {
                SET_GPR_U32(&invocation.context, 29, invocationStackTop());
            }
            running->invocations.push_back(std::move(invocation));
            continue;
        }

        if (!m_runtime.hasFunction(context.pc))
        {
            if (!running->invocations.empty())
            {
                context.pc = 0u;
            }
            else
            {
                m_runtime.reportMissingFunction(m_rdram,
                                                &context,
                                                context.pc,
                                                context.pc,
                                                PS2Runtime::GuestBranchKind::DirectJump,
                                                "EE scheduler");
                makeDormant(*running);
                m_currentThreadId = 0;
            }
            continue;
        }
        PS2Runtime::RecompiledFunction function = m_runtime.lookupFunction(context.pc);

        if (checkpointDue(kGuestDispatchCycles))
        {
            continue;
        }

        try
        {
            m_insideInterrupt = !running->invocations.empty() && running->invocations.back().kind == GuestInvocationKind::Interrupt;
            m_guestExecuting.store(true, std::memory_order_release);
            function(m_rdram, &context, &m_runtime);
            m_guestExecuting.store(false, std::memory_order_release);
            m_insideInterrupt = false;
        }
        catch (const EeDispatcherTransfer &)
        {
            m_guestExecuting.store(false, std::memory_order_release);
            m_insideInterrupt = false;
        }
        catch (...)
        {
            m_guestExecuting.store(false, std::memory_order_release);
            m_running.store(false, std::memory_order_release);
            publishSnapshot();
            throw;
        }

        processPendingEvents();
        if (m_rescheduleRequested && m_currentThreadId != 0 &&
            !interruptInvocationActive(currentThread()))
        {
            GuestThread *preempted = currentThread();
            assert(preempted != nullptr);
            enqueueReady(*preempted, !m_timeSliceExpired);
            m_currentThreadId = 0;
            m_rescheduleRequested = false;
            m_timeSliceExpired = false;
        }
    }

    m_guestExecuting.store(false, std::memory_order_release);
    m_running.store(false, std::memory_order_release);
    copyMainContextToRuntime();
    publishSnapshot();
}

void EeScheduler::requestStop()
{
    m_stopRequested.store(true, std::memory_order_release);
    invalidateFastLimit();
    m_checkpointPending.store(true, std::memory_order_release);
    invalidateFastLimit();
    m_eventCv.notify_all();
}

void EeScheduler::postEvent(EeEvent event)
{
    if (event.type == EeEventType::Stop)
    {
        requestStop();
        return;
    }

    {
        std::lock_guard lock(m_eventMutex);
        m_events.push_back(event);
        m_checkpointPending.store(true, std::memory_order_release);
        invalidateFastLimit();
    }
    m_eventCv.notify_one();
}

bool EeScheduler::checkpointDue(uint32_t cycles) noexcept
{
    return checkpointDueCharged(scaleCycles(cycles));
}

uint32_t EeScheduler::cycleScaleFromEnvironment() noexcept
{
    const char *env = std::getenv("PS2X_EE_CYCLE_SCALE");
    const unsigned long percent = env ? std::strtoul(env, nullptr, 10) : 100ul;
    return percent >= 1ul && percent <= 1000ul ? static_cast<uint32_t>((percent * 256ul + 50ul) / 100ul) : 256u;
}

bool EeScheduler::checkpointDueCharged(uint64_t charged) noexcept
{
    accountCharged(charged);

    if (m_checkpointPending.load(std::memory_order_acquire) ||
        m_stopRequested.load(std::memory_order_acquire))
    {
        return true;
    }

    const uint64_t nextEventCycle = m_nextDeadlineCycle.load(std::memory_order_acquire);
    if (nextEventCycle != 0u && m_eeCycle >= nextEventCycle)
    {
        m_checkpointPending.store(true, std::memory_order_release);
        invalidateFastLimit();
        return true;
    }

    if (m_eeCycle < m_sliceEndCycle)
    {
        refreshFastLimit();
        return false;
    }

    const GuestThread *running = currentThread();
    if (running != nullptr && !interruptInvocationActive(running) &&
        hasReadyAtOrAbovePriority(running->currentPriority))
    {
        m_rescheduleRequested = true;
        m_timeSliceExpired = true;
        return true;
    }

    renewTimeSlice();
    refreshFastLimit();
    return false;
}

// Called by the executor when a checkpoint found nothing due: from here to the cycle computed below the
// next ones have nothing to look at. A change made meanwhile by another thread (an event, a stop, an earlier
// deadline) zeroes the limit after making it; reading its inputs again after the store catches the case where
// that zero came first.
void EeScheduler::refreshFastLimit() noexcept
{
    uint64_t limit = 0u;
    const uint64_t nextEventCycle = m_nextDeadlineCycle.load(std::memory_order_acquire);
    if (m_cycleScaleQ8 == 256u && !m_checkpointPending.load(std::memory_order_acquire) &&
        !m_stopRequested.load(std::memory_order_acquire))
    {
        limit = std::min(m_accountedCycle + m_accountBatchCycles, m_sliceEndCycle);
        if (nextEventCycle != 0u)
            limit = std::min(limit, nextEventCycle);
    }
    m_fastLimitCycle.store(limit, std::memory_order_seq_cst);
    if (limit != 0u && (m_checkpointPending.load(std::memory_order_seq_cst) || m_stopRequested.load(std::memory_order_seq_cst) ||
                        m_nextDeadlineCycle.load(std::memory_order_seq_cst) != nextEventCycle))
        m_fastLimitCycle.store(0u, std::memory_order_seq_cst);
}

uint64_t EeScheduler::accountBatchFromEnvironment() noexcept
{
    const char *env = std::getenv("PS2X_EE_ACCOUNT_BATCH");
    // 1024 cycles (3.5 us of guest time) is still below what the timers (2048) and the IOP (4096) work in.
    const unsigned long value = env ? std::strtoul(env, nullptr, 10) : 1024ul;
    return static_cast<uint64_t>(value ? value : 1ul) * kEeSpeed;
}

void EeScheduler::accountCycles(uint32_t cycles) noexcept
{
    const uint64_t charged = (cycles != 0u ? cycles : 1u) * kEeSpeed; // the caller counts the console's cycles
    m_idleCycles += charged;
    accountCharged(charged);
}

void EeScheduler::accountCharged(uint64_t charged) noexcept
{
    // Checkpoints come every few guest instructions (8 to 32 cycles each). The EE clock moves at each of
    // them, but the timers and the IOP are only told in batches: they run on quanta far larger than this
    // anyway. PS2X_EE_ACCOUNT_BATCH=<cycles> sets the batch (1 = every checkpoint).
    m_eeCycle += charged;
    if (__builtin_expect(m_eeCycle - m_accountedCycle < m_accountBatchCycles, 1))
        return;
    if (g_consoleSpeedRequest != 0u)
    {
        g_consoleSpeedUntil = std::max(g_consoleSpeedUntil, m_eeCycle + g_consoleSpeedRequest);
        g_consoleSpeedRequest = 0u;
    }
    const uint64_t work = workCycles() - g_accountedWork;
    g_accountedWork += work;
    if (m_eeCycle < g_consoleSpeedUntil)
    {
        const uint64_t slower = work * (kEeSpeed - 1u);
        m_idleCycles += slower;
        m_eeCycle += slower;
    }
    const uint64_t elapsed = (m_eeCycle - m_accountedCycle) / kEeSpeed;
    m_accountedCycle += elapsed * kEeSpeed;
    m_pendingEeTimerInterrupts |= m_runtime.memory().advanceEeTimers(elapsed);
    m_runtime.advanceIopEeCycles(elapsed);
    if (m_pendingEeTimerInterrupts != 0u || g_ps2xDmacCompletionQueued.load(std::memory_order_acquire))
    {
        m_checkpointPending.store(true, std::memory_order_release);
        invalidateFastLimit();
    }
}

bool EeScheduler::isExecutingGuest() const noexcept
{
    return m_guestExecuting.load(std::memory_order_acquire);
}

void EeScheduler::setupCurrentThread(uint32_t stack, uint32_t stackSize, uint32_t gp)
{
    assertExecutor();
    GuestThread *target = currentThread();
    if (!target)
    {
        return;
    }

    target->stack = stack;
    target->stackSize = stackSize;
    target->gp = gp;
    publishSnapshot();
}

int EeScheduler::createThread(const EeThreadCreateParams &params)
{
    assertExecutor();
    if (params.priority < 1 || params.priority >= kPriorityCount)
    {
        return KE_ILLEGAL_PRIORITY;
    }

    const int id = allocateThreadId();
    if (id == 0)
    {
        return KE_ERROR;
    }

    GuestThread thread{};
    thread.id = id;
    thread.entry = params.entry;
    thread.stack = params.stack;
    thread.stackSize = params.stackSize;
    thread.gp = params.gp;
    thread.attr = params.attr;
    thread.option = params.option;
    thread.initialPriority = params.priority;
    thread.currentPriority = params.priority;
    thread.status = EeThreadStatus::Dormant;
    m_threads.emplace(id, std::move(thread));
    publishSnapshot();
    return id;
}

int EeScheduler::deleteThread(int id, uint32_t &ownedStack)
{
    assertExecutor();
    ownedStack = 0;
    if (id <= kMainThreadId)
    {
        return KE_ILLEGAL_THID;
    }
    auto it = m_threads.find(id);
    if (it == m_threads.end())
    {
        return KE_UNKNOWN_THID;
    }
    if (it->second.status != EeThreadStatus::Dormant)
    {
        return KE_NOT_DORMANT;
    }
    if (it->second.ownsStack)
    {
        ownedStack = it->second.stack;
    }
    m_threads.erase(it);
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::startThread(int id, uint32_t arg, const R5900Context &caller, bool interruptSafe)
{
    assertExecutor();
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status != EeThreadStatus::Dormant)
    {
        return KE_NOT_DORMANT;
    }

    target->context = R5900Context{};
    target->context.pc = target->entry;
    target->arg = arg;
    target->suspendCount = 0;
    target->wakeupCount = 0;
    target->wait = {};
    SET_GPR_U32(&target->context, 4, arg);
    SET_GPR_U32(&target->context, 28, target->gp != 0u ? target->gp : getRegU32(&caller, 28));
    const uint32_t stackTop = target->stack != 0u
                                  ? (target->stack + target->stackSize) & ~0xFu
                                  : getRegU32(&caller, 29);
    SET_GPR_U32(&target->context, 29, stackTop);
    SET_GPR_U32(&target->context, 31, 0u);
    enqueueReady(*target);
    requestPreemptionIfHigher(*target, interruptSafe);
    publishSnapshot();
    return KE_OK;
}

[[noreturn]] void EeScheduler::exitCurrent(bool deleteThreadRecord)
{
    assertExecutor();
    GuestThread *exiting = currentThread();
    assert(exiting != nullptr);
    const int id = exiting->id;
    const uint32_t ownedStack = deleteThreadRecord && exiting->ownsStack ? exiting->stack : 0u;
    makeDormant(*exiting);
    m_currentThreadId = 0;
    if (deleteThreadRecord && id != kMainThreadId)
    {
        m_threads.erase(id);
    }
    if (ownedStack != 0u)
    {
        m_runtime.guestFree(ownedStack);
    }
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

int EeScheduler::terminateThread(int id, uint32_t &ownedStack, bool interruptSafe)
{
    assertExecutor();
    ownedStack = 0;
    if (id == 0 || id == m_currentThreadId)
    {
        return KE_ILLEGAL_THID;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status == EeThreadStatus::Dormant)
    {
        return KE_DORMANT;
    }
    if (target->ownsStack)
    {
        ownedStack = target->stack;
        target->ownsStack = false;
    }
    makeDormant(*target);
    (void)interruptSafe;
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::suspendThread(int id, bool interruptSafe)
{
    assertExecutor();
    if (id == 0)
    {
        id = m_currentThreadId;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status == EeThreadStatus::Dormant)
    {
        return KE_DORMANT;
    }

    ++target->suspendCount;
    switch (target->status)
    {
    case EeThreadStatus::Running:
        target->status = EeThreadStatus::Suspended;
        m_currentThreadId = 0;
        m_rescheduleRequested = true;
        break;
    case EeThreadStatus::Ready:
        removeReady(*target);
        target->status = EeThreadStatus::Suspended;
        break;
    case EeThreadStatus::Waiting:
        target->status = EeThreadStatus::WaitingSuspended;
        break;
    case EeThreadStatus::WaitingSuspended:
    case EeThreadStatus::Suspended:
        break;
    case EeThreadStatus::Dormant:
        break;
    }
    if (interruptSafe && m_insideInterrupt)
    {
        m_rescheduleRequested = true;
    }
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::resumeThread(int id, bool interruptSafe)
{
    assertExecutor();
    if (id == 0)
    {
        return KE_ILLEGAL_THID;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->suspendCount == 0)
    {
        return KE_NOT_SUSPEND;
    }
    --target->suspendCount;
    if (target->suspendCount != 0)
    {
        return KE_OK;
    }
    if (target->status == EeThreadStatus::WaitingSuspended)
    {
        target->status = EeThreadStatus::Waiting;
    }
    else if (target->status == EeThreadStatus::Suspended)
    {
        enqueueReady(*target);
        requestPreemptionIfHigher(*target, interruptSafe);
    }
    publishSnapshot();
    return KE_OK;
}

void EeScheduler::sleepCurrent()
{
    assertExecutor();
    GuestThread *self = currentThread();
    assert(self != nullptr);
    if (self->wakeupCount != 0u)
    {
        --self->wakeupCount;
        setReturnS32(&self->activeContext(), KE_OK);
        return;
    }
    blockCurrent(EeWaitState{EeWaitReason::Sleep, std::monostate{}});
}

int EeScheduler::wakeupThread(int id, bool interruptSafe)
{
    assertExecutor();
    if (id == 0 || id == m_currentThreadId)
    {
        return KE_ILLEGAL_THID;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status == EeThreadStatus::Dormant)
    {
        return KE_DORMANT;
    }
    if ((target->status == EeThreadStatus::Waiting || target->status == EeThreadStatus::WaitingSuspended) &&
        target->wait.reason == EeWaitReason::Sleep)
    {
        makeReady(*target, KE_OK, interruptSafe);
    }
    else
    {
        ++target->wakeupCount;
    }
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::cancelWakeup(int id)
{
    assertExecutor();
    if (id == 0)
    {
        id = m_currentThreadId;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    const int old = static_cast<int>(target->wakeupCount);
    target->wakeupCount = 0;
    publishSnapshot();
    return old;
}

int EeScheduler::changePriority(int id, int priority, bool interruptSafe, int &oldPriority)
{
    assertExecutor();
    if (priority < 1 || priority >= kPriorityCount)
    {
        return KE_ILLEGAL_PRIORITY;
    }
    if (id == 0)
    {
        id = m_currentThreadId;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    oldPriority = target->currentPriority;
    if (target->status == EeThreadStatus::Ready)
    {
        removeReady(*target);
        target->currentPriority = priority;
        enqueueReady(*target);
        requestPreemptionIfHigher(*target, interruptSafe);
    }
    else
    {
        target->currentPriority = priority;
        if (target->status == EeThreadStatus::Running)
        {
            for (int p = 0; p < target->currentPriority; ++p)
            {
                if (!m_readyQueues[p].empty())
                {
                    m_rescheduleRequested = true;
                    break;
                }
            }
        }
    }
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::rotateReadyQueue(int priority, bool interruptSafe)
{
    assertExecutor();
    if (priority == 0)
    {
        const GuestThread *self = currentThread();
        priority = self ? self->currentPriority : 0;
    }
    if (priority < 0 || priority >= kPriorityCount)
    {
        return KE_ILLEGAL_PRIORITY;
    }

    GuestThread *self = currentThread();
    if (self && self->currentPriority == priority)
    {
        enqueueReady(*self);
        m_currentThreadId = 0;
        m_rescheduleRequested = true;
    }
    else
    {
        auto &queue = m_readyQueues[priority];
        if (queue.size() > 1u)
        {
            const int head = queue.front();
            queue.pop_front();
            queue.push_back(head);
        }
    }
    (void)interruptSafe;
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::releaseWait(int id, bool interruptSafe)
{
    assertExecutor();
    if (id == 0)
    {
        return KE_ILLEGAL_THID;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status != EeThreadStatus::Waiting && target->status != EeThreadStatus::WaitingSuspended)
    {
        return KE_NOT_WAIT;
    }
    removeFromWaitObject(*target);
    makeReady(*target, KE_RELEASE_WAIT, interruptSafe);
    publishSnapshot();
    return KE_OK;
}

void EeScheduler::transferIfRequested(bool interruptSafe)
{
    assertExecutor();
    if (interruptSafe || m_insideInterrupt || !m_rescheduleRequested)
    {
        return;
    }
    if (m_currentThreadId != 0)
    {
        GuestThread *self = currentThread();
        assert(self != nullptr);
        enqueueReady(*self, true);
        m_currentThreadId = 0;
    }
    m_rescheduleRequested = false;
    m_timeSliceExpired = false;
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

int EeScheduler::createSemaphore(int initCount, int maxCount, uint32_t attr, uint32_t option)
{
    assertExecutor();
    if (maxCount <= 0 || initCount < 0 || initCount > maxCount)
    {
        return KE_ERROR;
    }
    const int id = allocatePositiveId(m_nextSemaphoreId, m_semaphores);
    if (id == 0)
    {
        return KE_ERROR;
    }
    EeSemaphore semaphore{};
    semaphore.id = id;
    semaphore.count = initCount;
    semaphore.maxCount = maxCount;
    semaphore.initCount = initCount;
    semaphore.attr = attr;
    semaphore.option = option;
    m_semaphores.emplace(id, std::move(semaphore));
    publishSnapshot();
    return id;
}

int EeScheduler::deleteSemaphore(int id, bool interruptSafe)
{
    assertExecutor();
    auto it = m_semaphores.find(id);
    if (it == m_semaphores.end())
    {
        return KE_UNKNOWN_SEMID;
    }
    std::deque<int> waiters = std::move(it->second.waiters);
    m_semaphores.erase(it);
    for (const int threadId : waiters)
    {
        if (GuestThread *waiter = thread(threadId))
        {
            makeReady(*waiter, KE_WAIT_DELETE, interruptSafe);
        }
    }
    publishSnapshot();
    return id;
}

int EeScheduler::signalSemaphore(int id, bool interruptSafe)
{
    assertExecutor();
    EeSemaphore *object = semaphore(id);
    if (!object)
    {
        return KE_UNKNOWN_SEMID;
    }
    if (!object->waiters.empty())
    {
        const int waiterId = object->waiters.front();
        object->waiters.pop_front();
        GuestThread *waiter = thread(waiterId);
        assert(waiter != nullptr);
        makeReady(*waiter, id, interruptSafe);
        publishSnapshot();
        return id;
    }
    if (object->count == object->maxCount)
    {
        return KE_SEMA_OVF;
    }
    ++object->count;
    publishSnapshot();
    return id;
}

int EeScheduler::pollSemaphore(int id)
{
    assertExecutor();
    EeSemaphore *object = semaphore(id);
    if (!object)
    {
        return KE_UNKNOWN_SEMID;
    }
    if (object->count == 0)
    {
        return KE_SEMA_ZERO;
    }
    --object->count;
    publishSnapshot();
    return id;
}

void EeScheduler::waitSemaphore(int id)
{
    assertExecutor();
    EeSemaphore *object = semaphore(id);
    if (!object)
    {
        GuestThread *self = currentThread();
        assert(self != nullptr);
        setReturnS32(&self->activeContext(), KE_UNKNOWN_SEMID);
        return;
    }
    if (object->count != 0)
    {
        --object->count;
        GuestThread *self = currentThread();
        assert(self != nullptr);
        setReturnS32(&self->activeContext(), id);
        publishSnapshot();
        return;
    }
    GuestThread *self = currentThread();
    assert(self != nullptr);
    object->waiters.push_back(self->id);
    blockCurrent(EeWaitState{EeWaitReason::Semaphore, EeSemaphoreWait{id}});
}

int EeScheduler::createEventFlag(uint32_t initialBits, uint32_t attr, uint32_t option)
{
    assertExecutor();
    const int id = allocatePositiveId(m_nextEventFlagId, m_eventFlags);
    if (id == 0)
    {
        return KE_ERROR;
    }
    EeEventFlag flag{};
    flag.id = id;
    flag.attr = attr;
    flag.option = option;
    flag.initBits = initialBits;
    flag.bits = initialBits;
    m_eventFlags.emplace(id, std::move(flag));
    publishSnapshot();
    return id;
}

int EeScheduler::deleteEventFlag(int id, bool interruptSafe)
{
    assertExecutor();
    auto it = m_eventFlags.find(id);
    if (it == m_eventFlags.end())
    {
        return KE_UNKNOWN_EVFID;
    }
    std::deque<int> waiters = std::move(it->second.waiters);
    m_eventFlags.erase(it);
    for (const int threadId : waiters)
    {
        if (GuestThread *waiter = thread(threadId))
        {
            makeReady(*waiter, KE_WAIT_DELETE, interruptSafe);
        }
    }
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::setEventFlag(int id, uint32_t bits, bool interruptSafe)
{
    assertExecutor();
    EeEventFlag *flag = eventFlag(id);
    if (!flag)
    {
        return KE_UNKNOWN_EVFID;
    }
    flag->bits |= bits;
    finishEventWaiters(*flag, interruptSafe);
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::clearEventFlag(int id, uint32_t mask)
{
    assertExecutor();
    EeEventFlag *flag = eventFlag(id);
    if (!flag)
    {
        return KE_UNKNOWN_EVFID;
    }
    flag->bits &= mask;
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::pollEventFlag(int id, uint32_t bits, uint32_t mode, uint32_t &observedBits)
{
    assertExecutor();
    EeEventFlag *flag = eventFlag(id);
    if (!flag)
    {
        return KE_UNKNOWN_EVFID;
    }
    if (!eventCondition(flag->bits, bits, mode))
    {
        return KE_EVF_COND;
    }
    observedBits = flag->bits;
    if ((mode & WEF_CLEAR_ALL) != 0u)
    {
        flag->bits = 0;
    }
    else if ((mode & WEF_CLEAR) != 0u)
    {
        flag->bits &= ~bits;
    }
    publishSnapshot();
    return KE_OK;
}

void EeScheduler::waitEventFlag(int id, uint32_t bits, uint32_t mode, uint32_t resultAddress)
{
    assertExecutor();
    EeEventFlag *flag = eventFlag(id);
    GuestThread *self = currentThread();
    assert(self != nullptr);
    if (!flag)
    {
        setReturnS32(&self->activeContext(), KE_UNKNOWN_EVFID);
        return;
    }
    if (eventCondition(flag->bits, bits, mode))
    {
        const uint32_t observed = flag->bits;
        writeGuestU32(resultAddress, observed);
        if ((mode & WEF_CLEAR_ALL) != 0u)
        {
            flag->bits = 0;
        }
        else if ((mode & WEF_CLEAR) != 0u)
        {
            flag->bits &= ~bits;
        }
        setReturnS32(&self->activeContext(), KE_OK);
        publishSnapshot();
        return;
    }
    flag->waiters.push_back(self->id);
    blockCurrent(EeWaitState{EeWaitReason::EventFlag,
                             EeEventFlagWait{id, bits, mode, resultAddress}});
}

int EeScheduler::setAlarm(uint16_t ticks,
                          uint32_t handler,
                          uint32_t argument,
                          uint32_t gp,
                          uint32_t sp)
{
    assertExecutor();
    if (handler == 0u || !m_runtime.hasFunction(handler))
    {
        return KE_ERROR;
    }
    const int id = allocatePositiveId(m_nextAlarmId, m_alarms);
    if (id == 0)
    {
        return KE_ERROR;
    }
    m_alarms.emplace(id, EeAlarm{id, ticks, handler, argument, gp, sp});
    const uint64_t tickCount = ticks == 0u ? 1u : static_cast<uint64_t>(ticks);
    scheduleEvent(m_eeCycle + tickCount * kAlarmTickCycles,
                  std::chrono::steady_clock::now() + std::chrono::microseconds(tickCount * kAlarmTickMicroseconds),
                  EeEvent{EeEventType::Alarm, static_cast<uint32_t>(id), 0});
    return id;
}

int EeScheduler::cancelAlarm(int id)
{
    assertExecutor();
    if (m_alarms.erase(id) == 0u)
    {
        return KE_ERROR;
    }
    {
        std::lock_guard lock(m_eventMutex);
        std::erase_if(m_deadlines, [id](const ScheduledEvent &scheduled)
                      { return scheduled.event.type == EeEventType::Alarm &&
                               scheduled.event.id == static_cast<uint32_t>(id); });
        updateNextDeadline();
    }
    return KE_OK;
}

void EeScheduler::queueInvocation(GuestInvocation invocation)
{
    assertExecutor();
    // INTC/DMAC pending causes are latched bits, not an unbounded count of
    // host callbacks. Keep one pending delivery per registered IRQ handler.
    // An active handler may still acquire one pending re-delivery.
    if (invocation.kind == GuestInvocationKind::Interrupt &&
        std::any_of(m_pendingInvocations.begin(), m_pendingInvocations.end(),
                    [&](const GuestInvocation &pending) {
                        return pending.kind == GuestInvocationKind::Interrupt && pending.tag == invocation.tag;
                    }))
    {
        return;
    }
    invocation.sequence = ++m_invocationSequence;
    m_pendingInvocations.push_back(std::move(invocation));
    // Bounded diagnostics: identify producers and the active callback when delivery stalls.
    const size_t queued = m_pendingInvocations.size();
    // Read once: this runs at every interrupt, and on Windows a getenv costs tens of thousands of cycles.
    static const bool traceQueue = std::getenv("PS2X_CALLBACK_QUEUE_TRACE") != nullptr;
    if (traceQueue && queued >= 64 && (queued & (queued - 1)) == 0)
    {
        size_t counts[8]{};
        for (const auto &pending : m_pendingInvocations)
            ++counts[static_cast<unsigned>(pending.kind)];
        const GuestThread *owner = currentThread();
        std::fprintf(stderr, "[callback-queue] size=%zu IRQ=%zu RPC=%zu HLE=%zu SIF=%zu newest-kind=%u tag=%llx pc=%x active=%zu active-pc=%x\n",
                     queued, counts[0], counts[3], counts[6], counts[7],
                     unsigned(m_pendingInvocations.back().kind),
                     (unsigned long long)m_pendingInvocations.back().tag,
                     m_pendingInvocations.back().context.pc,
                     owner ? owner->invocations.size() : 0,
                     owner && !owner->invocations.empty() ? owner->invocations.back().context.pc : 0);
    }
    m_checkpointPending.store(true, std::memory_order_release);
    invalidateFastLimit();
}

[[noreturn]] void EeScheduler::invokeCurrent(GuestInvocation invocation)
{
    assertExecutor();
    GuestThread *owner = currentThread();
    assert(owner != nullptr);
    if (getRegU32(&invocation.context, 29) == 0u)
    {
        SET_GPR_U32(&invocation.context, 29, invocationStackTop());
    }
    invocation.sequence = ++m_invocationSequence;
    owner->invocations.push_back(std::move(invocation));
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

[[noreturn]] void EeScheduler::invokeCurrentSequence(std::vector<GuestInvocation> invocations)
{
    assertExecutor();
    GuestThread *owner = currentThread();
    assert(owner != nullptr);
    assert(!invocations.empty());
    for (auto it = invocations.rbegin(); it != invocations.rend(); ++it)
    {
        if (getRegU32(&it->context, 29) == 0u)
        {
            SET_GPR_U32(&it->context, 29, invocationStackTop());
        }
        it->sequence = ++m_invocationSequence;
        owner->invocations.push_back(std::move(*it));
    }
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

bool EeScheduler::hasInvocation(GuestInvocationKind kind, uint64_t tag) const
{
    const GuestThread *owner = currentThread();
    if (!owner)
    {
        return false;
    }
    return std::any_of(owner->invocations.begin(), owner->invocations.end(),
                       [kind, tag](const GuestInvocation &invocation)
                       {
                           return invocation.kind == kind && invocation.tag == tag;
                       });
}

uint32_t EeScheduler::invocationStackTop()
{
    assertExecutor();
    const GuestThread *owner = currentThread();
    if (!owner)
    {
        throw std::logic_error("EE invocation stack requested without a current guest context");
    }
    const size_t depth = owner ? owner->invocations.size() : 0u;
    const uint64_t key = (static_cast<uint64_t>(static_cast<uint32_t>(owner->id)) << 32u) |
                         static_cast<uint32_t>(depth);
    const auto existing = m_invocationStackTops.find(key);
    if (existing != m_invocationStackTops.end())
    {
        return existing->second;
    }
    constexpr uint32_t kInvocationStackSize = 0x4000u;
    const uint32_t top = m_runtime.reserveAsyncCallbackStack(kInvocationStackSize, 16u);
    if (top == 0u)
    {
        throw std::runtime_error("EE invocation stack space exhausted");
    }
    m_invocationStackTops.emplace(key, top);
    return top;
}

int EeScheduler::addIrqHandler(bool dmac,
                               uint32_t cause,
                               uint32_t handler,
                               bool append,
                               uint32_t argument,
                               uint32_t gp,
                               uint32_t sp)
{
    assertExecutor();
    auto &handlers = dmac ? m_dmacHandlers : m_intcHandlers;
    int &nextId = dmac ? m_nextDmacHandlerId : m_nextIntcHandlerId;
    const int id = allocatePositiveId(nextId, handlers);
    if (id == 0)
    {
        return KE_ERROR;
    }
    int &head = dmac ? m_dmacHeadOrder : m_intcHeadOrder;
    int &tail = dmac ? m_dmacTailOrder : m_intcTailOrder;
    handlers.emplace(id,
                     EeIrqHandler{id,
                                  cause,
                                  handler,
                                  argument,
                                  gp,
                                  sp,
                                  true,
                                  append ? ++tail : --head});
    return id;
}

int EeScheduler::removeIrqHandler(bool dmac, uint32_t cause, int id)
{
    assertExecutor();
    auto &handlers = dmac ? m_dmacHandlers : m_intcHandlers;
    auto it = handlers.find(id);
    if (it != handlers.end() && it->second.cause == cause)
    {
        handlers.erase(it);
    }
    return KE_OK;
}

int EeScheduler::setIrqHandlerEnabled(bool dmac, int id, bool enabled)
{
    assertExecutor();
    auto &handlers = dmac ? m_dmacHandlers : m_intcHandlers;
    auto it = handlers.find(id);
    if (it != handlers.end())
    {
        it->second.enabled = enabled;
    }
    return KE_OK;
}

int EeScheduler::setIrqCauseEnabled(bool dmac, uint32_t cause, bool enabled)
{
    assertExecutor();
    if (cause < 32u)
    {
        uint32_t &mask = dmac ? m_enabledDmacMask : m_enabledIntcMask;
        if (enabled)
        {
            mask |= 1u << cause;
        }
        else
        {
            mask &= ~(1u << cause);
        }
    }
    return KE_OK;
}

void EeScheduler::dispatchIrq(bool dmac, uint32_t cause)
{
    assertExecutor();
    const uint32_t mask = dmac ? m_enabledDmacMask : m_enabledIntcMask;
    if (cause < 32u && (mask & (1u << cause)) == 0u)
    {
        return;
    }
    const auto &handlers = dmac ? m_dmacHandlers : m_intcHandlers;
    std::vector<EeIrqHandler> matching;
    for (const auto &[id, handler] : handlers)
    {
        (void)id;
        if (handler.enabled && handler.cause == cause && handler.handler != 0u &&
            m_runtime.hasFunction(handler.handler))
        {
            matching.push_back(handler);
        }
    }
    std::sort(matching.begin(), matching.end(), [](const EeIrqHandler &left, const EeIrqHandler &right)
              { return left.order < right.order; });
    for (const EeIrqHandler &handler : matching)
    {
        GuestInvocation invocation{};
        invocation.kind = GuestInvocationKind::Interrupt;
        invocation.tag = (static_cast<uint64_t>(dmac) << 63u) |
                         (static_cast<uint64_t>(cause) << 32u) | static_cast<uint32_t>(handler.id);
        invocation.context.pc = handler.handler;
        SET_GPR_U32(&invocation.context, 4, cause);
        SET_GPR_U32(&invocation.context, 5, handler.argument);
        SET_GPR_U32(&invocation.context, 28, handler.gp);
        SET_GPR_U32(&invocation.context, 29, 0u);
        SET_GPR_U32(&invocation.context, 31, 0u);
        queueInvocation(std::move(invocation));
    }
}

void EeScheduler::setVSyncFlag(uint32_t flagAddress, uint32_t tickAddress)
{
    assertExecutor();
    m_vsyncFlagAddress = flagAddress;
    m_vsyncTickAddress = tickAddress;
    writeGuestU32(flagAddress, 0u);
    if (tickAddress != 0u)
    {
        const uint32_t physical = tickAddress & 0x1FFFFFFFu;
        if (m_rdram && physical <= PS2_RAM_SIZE - sizeof(uint64_t))
        {
            const uint64_t zero = 0u;
            std::memcpy(m_rdram + physical, &zero, sizeof(zero));
        }
    }
}

uint64_t EeScheduler::currentVSyncTick() const noexcept
{
    return m_vsyncTick;
}

uint32_t EeScheduler::setGsVSyncCallback(uint32_t callback, uint32_t gp, uint32_t sp)
{
    assertExecutor();
    (void)sp;
    const uint32_t previous = m_gsVSyncCallback;
    m_gsVSyncCallback = callback;
    m_gsVSyncCallbackGp = gp;
    m_gsVSyncCallbackSp = 0u;
    return previous;
}

[[noreturn]] void EeScheduler::waitVSync(uint64_t afterTick, int fixedResult, std::function<void(R5900Context &)> completion)
{
    blockCurrent(EeWaitState{
        EeWaitReason::VSync,
        EeVSyncWait{afterTick, fixedResult},
        std::move(completion)});
}

void EeScheduler::completeVSync(uint64_t tick)
{
    assertExecutor();
    std::vector<int> completed;
    for (const auto &[id, candidate] : m_threads)
    {
        if ((candidate.status == EeThreadStatus::Waiting || candidate.status == EeThreadStatus::WaitingSuspended) &&
            candidate.wait.reason == EeWaitReason::VSync &&
            std::get<EeVSyncWait>(candidate.wait.payload).afterTick < tick)
        {
            completed.push_back(id);
        }
    }
    std::sort(completed.begin(), completed.end());
    for (const int id : completed)
    {
        GuestThread *waiter = thread(id);
        assert(waiter != nullptr);
        const EeVSyncWait wait = std::get<EeVSyncWait>(waiter->wait.payload);
        const int result = wait.fixedResult >= 0
                               ? wait.fixedResult
                               : static_cast<int>((tick - 1u) & 1u);
        makeReady(*waiter, result, false);
    }
    publishSnapshot();
}

void EeScheduler::completeExternalWait(uint32_t type, uint64_t token, int result)
{
    assertExecutor();
    std::vector<int> completed;
    for (const auto &[id, candidate] : m_threads)
    {
        if ((candidate.status != EeThreadStatus::Waiting && candidate.status != EeThreadStatus::WaitingSuspended) ||
            (candidate.wait.reason != EeWaitReason::External &&
             candidate.wait.reason != EeWaitReason::Mpeg))
        {
            continue;
        }
        const auto &external = std::get<EeExternalWait>(candidate.wait.payload);
        if (external.type == type && external.token == token)
        {
            completed.push_back(id);
        }
    }
    std::sort(completed.begin(), completed.end());
    for (const int id : completed)
    {
        GuestThread *waiter = thread(id);
        assert(waiter != nullptr);
        makeReady(*waiter, result, false);
    }
    publishSnapshot();
}

[[noreturn]] void EeScheduler::waitExternal(EeWaitReason reason,
                                            uint32_t type,
                                            uint64_t token,
                                            std::function<void(R5900Context &)> completion)
{
    EeWaitState wait{reason, EeExternalWait{type, token}, std::move(completion)};
    blockCurrent(std::move(wait));
}

GuestThread *EeScheduler::thread(int id)
{
    auto it = m_threads.find(id);
    return it == m_threads.end() ? nullptr : &it->second;
}

const GuestThread *EeScheduler::thread(int id) const
{
    auto it = m_threads.find(id);
    return it == m_threads.end() ? nullptr : &it->second;
}

EeSemaphore *EeScheduler::semaphore(int id)
{
    auto it = m_semaphores.find(id);
    return it == m_semaphores.end() ? nullptr : &it->second;
}

const EeSemaphore *EeScheduler::semaphore(int id) const
{
    auto it = m_semaphores.find(id);
    return it == m_semaphores.end() ? nullptr : &it->second;
}

EeEventFlag *EeScheduler::eventFlag(int id)
{
    auto it = m_eventFlags.find(id);
    return it == m_eventFlags.end() ? nullptr : &it->second;
}

const EeEventFlag *EeScheduler::eventFlag(int id) const
{
    auto it = m_eventFlags.find(id);
    return it == m_eventFlags.end() ? nullptr : &it->second;
}

GuestThread *EeScheduler::currentThread()
{
    return thread(m_currentThreadId);
}

const GuestThread *EeScheduler::currentThread() const
{
    return thread(m_currentThreadId);
}

int EeScheduler::currentThreadId() const noexcept
{
    return m_currentThreadId;
}

R5900Context *EeScheduler::currentContext()
{
    GuestThread *self = currentThread();
    return self ? &self->activeContext() : nullptr;
}

uint8_t *EeScheduler::rdram() const noexcept
{
    return m_rdram;
}

void EeScheduler::bindMainContextForSyscall(R5900Context &ctx, uint8_t *rdram)
{
    if (m_executorThread == std::thread::id{})
    {
        reset(rdram, ctx);
        GuestThread *main = selectReady();
        assert(main != nullptr);
        makeRunning(*main);
        return;
    }
    assertExecutor();
    m_rdram = rdram;
    if (m_currentThreadId == 0)
    {
        GuestThread *main = thread(kMainThreadId);
        assert(main != nullptr);
        assert(main->status == EeThreadStatus::Ready);
        removeReady(*main);
        makeRunning(*main);
    }
}

EeKernelSnapshot EeScheduler::snapshot() const
{
    EeKernelSnapshot copy;
    {
        std::lock_guard lock(m_snapshotMutex);
        copy = m_snapshot;
    }
    const auto byId = [](const auto &left, const auto &right) { return left.id < right.id; };
    std::sort(copy.threads.begin(), copy.threads.end(), byId);
    std::sort(copy.semaphores.begin(), copy.semaphores.end(), byId);
    std::sort(copy.eventFlags.begin(), copy.eventFlags.end(), byId);
    return copy;
}

// Runs at every block and wake of the game, for readers that come a few times a second at most: it refills the same
// vectors, and putting them in order is left to snapshot().
void EeScheduler::publishSnapshot()
{
    std::lock_guard lock(m_snapshotMutex);
    EeKernelSnapshot &next = m_snapshot;
    next.sequence = ++m_snapshotSequence;
    next.eeCycle = m_eeCycle / kEeSpeed;
    next.sliceEndCycle = m_sliceEndCycle;
    next.nextEventCycle = m_nextDeadlineCycle.load(std::memory_order_acquire);
    next.runningThreadId = m_currentThreadId;
    next.threads.clear();
    next.threads.reserve(m_threads.size());
    for (const auto &[id, item] : m_threads)
    {
        if (id < 0)
        {
            continue;
        }
        EeThreadSnapshot snapshot{};
        snapshot.id = id;
        const R5900Context &context = item.activeContext();
        snapshot.pc = context.pc;
        snapshot.ra = getRegU32(&context, 31);
        snapshot.sp = getRegU32(&context, 29);
        snapshot.contextGp = getRegU32(&context, 28);
        snapshot.entry = item.entry;
        snapshot.stack = item.stack;
        snapshot.stackSize = item.stackSize;
        snapshot.gp = item.gp;
        snapshot.initialPriority = item.initialPriority;
        snapshot.currentPriority = item.currentPriority;
        snapshot.status = item.status;
        snapshot.waitReason = item.wait.reason;
        snapshot.waitId = waitObjectId(item.wait);
        snapshot.suspendCount = item.suspendCount;
        snapshot.wakeupCount = item.wakeupCount;
        snapshot.invocationDepth = static_cast<uint32_t>(item.invocations.size());
        next.threads.push_back(snapshot);
    }
    next.semaphores.clear();
    next.semaphores.reserve(m_semaphores.size());
    for (const auto &[id, item] : m_semaphores)
    {
        next.semaphores.push_back(EeSemaphoreSnapshot{id,
                                                      item.count,
                                                      item.maxCount,
                                                      static_cast<uint32_t>(item.waiters.size())});
    }
    next.eventFlags.clear();
    next.eventFlags.reserve(m_eventFlags.size());
    for (const auto &[id, item] : m_eventFlags)
    {
        next.eventFlags.push_back(EeEventFlagSnapshot{id,
                                                      item.bits,
                                                      item.initBits,
                                                      item.attr,
                                                      static_cast<uint32_t>(item.waiters.size())});
    }
}

void EeScheduler::assertExecutor() const
{
    assert(m_executorThread == std::this_thread::get_id());
}

int EeScheduler::allocateThreadId()
{
    for (int attempts = 0; attempts <= kLastThreadId - kFirstThreadId; ++attempts)
    {
        const int candidate = m_nextThreadId;
        m_nextThreadId = candidate == kLastThreadId ? kFirstThreadId : candidate + 1;
        if (!m_threads.contains(candidate))
        {
            return candidate;
        }
    }
    return 0;
}

GuestThread &EeScheduler::acquireInvocationThread()
{
    for (auto &[id, candidate] : m_threads)
    {
        if (id < 0 && candidate.status == EeThreadStatus::Dormant && candidate.invocations.empty())
        {
            return candidate;
        }
    }

    GuestThread dispatcher{};
    dispatcher.id = m_nextInvocationThreadId--;
    dispatcher.initialPriority = 0;
    dispatcher.currentPriority = 0;
    dispatcher.status = EeThreadStatus::Dormant;
    return m_threads.emplace(dispatcher.id, std::move(dispatcher)).first->second;
}

void EeScheduler::enqueueReady(GuestThread &item, bool front)
{
    assert(item.currentPriority >= 0 && item.currentPriority < kPriorityCount);
    item.status = EeThreadStatus::Ready;
    auto &queue = m_readyQueues[item.currentPriority];
    if (front)
    {
        queue.push_front(item.id);
    }
    else
    {
        queue.push_back(item.id);
    }
}

void EeScheduler::removeReady(GuestThread &item)
{
    if (item.status != EeThreadStatus::Ready)
    {
        return;
    }
    auto &queue = m_readyQueues[item.currentPriority];
    auto it = std::find(queue.begin(), queue.end(), item.id);
    assert(it != queue.end());
    queue.erase(it);
}

GuestThread *EeScheduler::selectReady()
{
    for (auto &queue : m_readyQueues)
    {
        if (queue.empty())
        {
            continue;
        }
        const int id = queue.front();
        queue.pop_front();
        GuestThread *selected = thread(id);
        assert(selected != nullptr);
        assert(selected->status == EeThreadStatus::Ready);
        return selected;
    }
    return nullptr;
}

void EeScheduler::makeRunning(GuestThread &item)
{
    assert(m_currentThreadId == 0);
    assert(item.status == EeThreadStatus::Ready);
    item.status = EeThreadStatus::Running;
    m_currentThreadId = item.id;
    renewTimeSlice();
}

void EeScheduler::makeDormant(GuestThread &item)
{
    removeReady(item);
    removeFromWaitObject(item);
    item.status = EeThreadStatus::Dormant;
    item.wait = {};
    item.resumeCompletion = {};
    item.suspendCount = 0;
    item.wakeupCount = 0;
    item.invocations.clear();
}

void EeScheduler::removeFromWaitObject(GuestThread &item)
{
    const int id = item.id;
    if (item.wait.reason == EeWaitReason::Semaphore)
    {
        const int objectId = std::get<EeSemaphoreWait>(item.wait.payload).id;
        if (EeSemaphore *object = semaphore(objectId))
        {
            auto it = std::find(object->waiters.begin(), object->waiters.end(), id);
            if (it != object->waiters.end())
            {
                object->waiters.erase(it);
            }
        }
    }
    else if (item.wait.reason == EeWaitReason::EventFlag)
    {
        const int objectId = std::get<EeEventFlagWait>(item.wait.payload).id;
        if (EeEventFlag *object = eventFlag(objectId))
        {
            auto it = std::find(object->waiters.begin(), object->waiters.end(), id);
            if (it != object->waiters.end())
            {
                object->waiters.erase(it);
            }
        }
    }
    item.wait = {};
}

void EeScheduler::blockCurrent(EeWaitState wait)
{
    GuestThread *self = currentThread();
    assert(self != nullptr);
    self->wait = std::move(wait);
    self->status = self->suspendCount == 0 ? EeThreadStatus::Waiting : EeThreadStatus::WaitingSuspended;
    m_currentThreadId = 0;
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

void EeScheduler::makeReady(GuestThread &item, int result, bool interruptSafe)
{
    auto completion = std::move(item.wait.completion);
    item.wait = {};
    setReturnS32(&item.activeContext(), result);
    item.resumeCompletion = std::move(completion);
    if (item.suspendCount != 0)
    {
        item.status = EeThreadStatus::Suspended;
        return;
    }
    enqueueReady(item);
    requestPreemptionIfHigher(item, interruptSafe);
}

void EeScheduler::requestPreemptionIfHigher(const GuestThread &readyThread, bool interruptSafe)
{
    const GuestThread *running = currentThread();
    if (!running || readyThread.currentPriority >= running->currentPriority)
    {
        return;
    }
    m_rescheduleRequested = true;
    if (interruptSafe || m_insideInterrupt)
    {
        m_checkpointPending.store(true, std::memory_order_release);
        invalidateFastLimit();
    }
}

void EeScheduler::applyPendingPreemption()
{
    // i-syscalls may ready another thread, but dispatch waits for ISR return.
    // Check the saved invocation, since m_insideInterrupt is reset at a checkpoint.
    if (!m_rescheduleRequested || interruptInvocationActive(currentThread()))
    {
        return;
    }
    if (m_currentThreadId == 0)
    {
        m_rescheduleRequested = false;
        m_timeSliceExpired = false;
        return;
    }
    GuestThread *self = currentThread();
    assert(self != nullptr);
    enqueueReady(*self, !m_timeSliceExpired);
    m_currentThreadId = 0;
    m_rescheduleRequested = false;
    m_timeSliceExpired = false;
}

void EeScheduler::processPendingEvents()
{
    assertExecutor();
    // A completed DMA channel has handlers to run in the guest. They used to be delivered only when the guest happened
    // to write an I/O register afterwards: a game that waits for its handler in a loop that writes none (Black's
    // frame flush does) sat there until an unrelated interrupt came, usually the end of the vertical blank ~2 ms
    // later, sometimes not before the next blank, which cost a whole frame.
    const bool dmacQueued = g_ps2xDmacCompletionQueued.load(std::memory_order_acquire) &&
                            g_ps2xDmacCompletionQueued.exchange(false, std::memory_order_acq_rel);
    if (m_runtime.memory().pollDmaRegisters() != 0 || dmacQueued)
        m_runtime.drainCompletedDmacHandlers(m_rdram);
    // Nearly every pass finds nothing to do (two passes per dispatch, a few events per blank), and then the rest of this
    // function would take both locks only to store what is already there. Whatever gives it work shows here: an event or a
    // stop from any thread sets m_checkpointPending, and the next deadline, which every change of the list recomputes, is
    // still ahead. The fast limit stays: it never goes past that deadline.
    const uint64_t nextDeadline = m_nextDeadlineCycle.load(std::memory_order_acquire);
    if (!m_checkpointPending.load(std::memory_order_acquire) && m_pendingEeTimerInterrupts == 0u && !m_rescheduleRequested &&
        (nextDeadline == 0u || m_eeCycle < nextDeadline) && !m_paused.load(std::memory_order_acquire) &&
        !m_stopRequested.load(std::memory_order_acquire))
    {
        return;
    }
    processDueDeadlines();
    const uint32_t timerInterrupts = m_pendingEeTimerInterrupts;
    m_pendingEeTimerInterrupts = 0u;
    for (uint32_t timer = 0u; timer < 4u; ++timer)
    {
        if ((timerInterrupts & (1u << timer)) != 0u)
        {
            dispatchIrq(false, 9u + timer);
        }
    }
    std::deque<EeEvent> pending;
    {
        std::lock_guard lock(m_eventMutex);
        pending.swap(m_events);
    }
    for (const EeEvent &event : pending)
    {
        processEvent(event);
    }

    {
        std::lock_guard lock(m_eventMutex);
        const uint64_t nextEventCycle = m_nextDeadlineCycle.load(std::memory_order_acquire);
        const bool cycleEventDue = nextEventCycle != 0u && m_eeCycle >= nextEventCycle;
        const bool pendingWork = !m_events.empty() || cycleEventDue || m_stopRequested.load(std::memory_order_acquire);
        m_checkpointPending.store(pendingWork, std::memory_order_release);
        invalidateFastLimit();
    }
    applyPendingPreemption();
}

void EeScheduler::setPaused(bool paused)
{
    std::lock_guard lock(m_eventMutex);
    if (paused == m_paused.load(std::memory_order_acquire))
        return;
    if (paused)
        m_pausedAt = std::chrono::steady_clock::now();
    else
    {
        const auto away = std::chrono::steady_clock::now() - m_pausedAt;
        for (ScheduledEvent &item : m_deadlines)
            if (item.hostDeadline != std::chrono::steady_clock::time_point{})
                item.hostDeadline += away;
    }
    m_paused.store(paused, std::memory_order_release);
    m_eventCv.notify_all();
}

void EeScheduler::processDueDeadlines()
{
    for (;;)
    {
        std::vector<ScheduledEvent> due;
        std::chrono::steady_clock::time_point pacingDeadline{};
        {
            std::unique_lock lock(m_eventMutex);
            // The in-game menu: the game waits here until it is closed.
            while (m_paused.load(std::memory_order_acquire) && !m_stopRequested.load(std::memory_order_acquire))
                m_eventCv.wait_for(lock, std::chrono::milliseconds(50));
            for (const ScheduledEvent &item : m_deadlines)
            {
                if (item.deadlineCycle <= m_eeCycle &&
                    (pacingDeadline == std::chrono::steady_clock::time_point{} ||
                     item.hostDeadline < pacingDeadline))
                {
                    pacingDeadline = item.hostDeadline;
                }
            }

            if (pacingDeadline == std::chrono::steady_clock::time_point{})
            {
                updateNextDeadline();
                return;
            }

            // The host clock is only read when a deadline is due in guest time (this runs at every pass of
            // the scheduler loop, and reading the clock was a measurable part of the game thread).
            if (std::chrono::steady_clock::now() < pacingDeadline)
            {
                const uint64_t waitBegin = ps2x_hitch::enabled() ? ps2x_hitch::nowNs() : 0u;
                m_eventCv.wait_until(lock, ps2x_wait::deadline(pacingDeadline), [this]()
                                     { return !m_events.empty() ||
                                              m_stopRequested.load(std::memory_order_acquire); });
                if (waitBegin != 0u)
                    g_hitch.pace += ps2x_hitch::nowNs() - waitBegin;
                if (!m_events.empty() || m_stopRequested.load(std::memory_order_acquire))
                {
                    updateNextDeadline();
                    return;
                }
            }

            const auto pacedNow = std::chrono::steady_clock::now();
            auto firstFuture = std::partition(m_deadlines.begin(), m_deadlines.end(),
                                              [this, pacedNow](const ScheduledEvent &item)
                                              { return item.deadlineCycle <= m_eeCycle &&
                                                       item.hostDeadline <= pacedNow; });
            due.insert(due.end(),
                       std::make_move_iterator(m_deadlines.begin()),
                       std::make_move_iterator(firstFuture));
            m_deadlines.erase(m_deadlines.begin(), firstFuture);
            updateNextDeadline();
        }

        std::sort(due.begin(), due.end(), [](const ScheduledEvent &left, const ScheduledEvent &right)
                  {
                      if (left.deadlineCycle != right.deadlineCycle)
                      {
                          return left.deadlineCycle < right.deadlineCycle;
                      }
                      if (left.event.type != right.event.type)
                      {
                          return left.event.type < right.event.type;
                      }
                      if (left.event.id != right.event.id)
                      {
                          return left.event.id < right.event.id;
                      }
                      return left.sequence < right.sequence; });

        if (due.empty())
        {
            return;
        }

        for (ScheduledEvent &scheduled : due)
        {
            if (scheduled.event.type == EeEventType::VBlankStart)
            {
                scheduleEvent(scheduled.deadlineCycle + kVBlankDurationCycles,
                              scheduled.hostDeadline + kVBlankDuration,
                              EeEvent{EeEventType::VBlankEnd, 0, m_vsyncTick + 1u});
                // The next blank keeps the phase of this one, so the rate does not drift. But when the game fell
                // behind (this blank came more than half a period late), the missed time is dropped instead of being
                // made up: otherwise the blanks that follow arrive back to back and the game runs visibly too fast
                // after every slow stretch. PS2X_VBLANK_CATCHUP=1 restores the old behaviour.
                static const bool catchUp = std::getenv("PS2X_VBLANK_CATCHUP") != nullptr;
                g_fieldsQ32 += g_blankFieldsQ32; // the blank that ends here
                if (g_consoleBlanksRequest != 0u)
                    g_consoleBlanksUntil = std::max(g_consoleBlanksUntil, m_eeCycle + g_consoleBlanksRequest);
                g_consoleBlanksRequest = 0u;
                setBlankRate(m_eeCycle < g_consoleBlanksUntil ? 60u : ps2xVblankHz());
                // More frames than the GPU can draw would pile up in the queues between here and there, and every so
                // often the game would stand still until they were drawn. With the picture this far behind, the blank
                // waits instead, and the game makes the frames that fit.
                if (g_blankHz > 60u)
                {
                    const auto waitBegin = std::chrono::steady_clock::now();
                    const auto giveUp = waitBegin + kLongestPictureWait;
                    bool waited = false;
                    while (ps2xPictureBehindNs() > kPictureBehindNs && std::chrono::steady_clock::now() < giveUp &&
                           !m_stopRequested.load(std::memory_order_acquire))
                    {
                        waited = true;
                        std::this_thread::sleep_for(std::chrono::microseconds(500));
                    }
                    if (waited)
                    {
                        ++g_blankWaits;
                        g_blankWaitNs += uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - waitBegin).count());
                    }
                    if (++g_blankCount >= g_blankHz * 2u)
                    {
                        if (ps2x_hitch::enabled())
                            std::fprintf(stderr, "[vblank] of %u: %u waited for the picture (%.1f ms), %u came too late to keep the pace (%.1f ms lost)\n", g_blankCount, g_blankWaits,
                                         double(g_blankWaitNs) / 1e6, g_blankLosses, double(g_blankLostNs) / 1e6);
                        g_blankCount = g_blankWaits = g_blankLosses = 0u;
                        g_blankWaitNs = g_blankLostNs = 0u;
                    }
                }
                uint64_t longer = 0u; // microseconds
                auto nextHostDeadline = nextBlankAfter(scheduled.hostDeadline);
                if (!catchUp)
                {
                    const auto hostNow = std::chrono::steady_clock::now();
                    if (hostNow > scheduled.hostDeadline)
                    {
                        const uint64_t late = uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(hostNow - scheduled.hostDeadline).count());
                        uint64_t seen = g_ps2xVblankLateMaxNs.load(std::memory_order_relaxed);
                        while (late > seen && !g_ps2xVblankLateMaxNs.compare_exchange_weak(seen, late, std::memory_order_relaxed))
                        {
                        }
                    }
                    const auto soonest = g_blankHz > 60u ? hostNow + blankPeriod() - blankPeriod() * latePeriodEighths() / 8 : hostNow + blankPeriod() / 2;
                    if (nextHostDeadline < soonest)
                    {
                        const auto dropped = hostNow - scheduled.hostDeadline;
                        nextHostDeadline = hostNow + blankPeriod();
                        g_ps2xVblankRebased.fetch_add(1u, std::memory_order_relaxed);
                        // With more blanks than the console's, half a period is little (3 ms at 165) and a PC may not
                        // keep up at all. The next blank is then worth the time that went by, for the game, which
                        // measures its frames, and for the sound: frames are lost, not speed.
                        if (g_blankHz > 60u)
                        {
                            ++g_blankLosses;
                            g_blankLostNs += uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(dropped).count());
                            longer = std::min<uint64_t>(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(dropped).count()), kMaxLongerBlankMicroseconds);
                            g_blankFieldsQ32 += ((longer * 60u) << 32u) / 1000000u;
                        }
                        else if (kIopKeepsRealTime)
                            m_runtime.advanceIopEeCycles(microsecondsToEeCycles(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(std::min<std::chrono::steady_clock::duration>(dropped, kMaxIopCredit)).count())));
                    }
                }
                scheduleEvent(scheduled.deadlineCycle + blankPeriodCycles() + microsecondsToEeCycles(longer) * kEeSpeed,
                              nextHostDeadline,
                              EeEvent{EeEventType::VBlankStart, 0, 0});
            }
            processEvent(scheduled.event);
        }
    }
}

void EeScheduler::processEvent(const EeEvent &event)
{
    switch (event.type)
    {
    case EeEventType::Stop:
        requestStop();
        break;
    case EeEventType::VBlankStart:
        ps2xMark('V');
        g_ps2xVblanks.fetch_add(1u, std::memory_order_relaxed);
        g_ps2xPresentArmed.store(true, std::memory_order_release);
        if (ps2x_hitch::enabled())
        {
            const GuestThread *running = currentThread();
            hitchCheck(running ? running->activeContext().pc : 0u, running ? getRegU32(&running->activeContext(), 31) : 0u);
        }
        ++m_vsyncTick;
        m_runtime.memory().gs().vsyncTick.store(m_vsyncTick, std::memory_order_release);
        if ((m_vsyncTick & 1u) != 0u)
        {
            m_runtime.memory().gs().csr.fetch_or(0x2000ull, std::memory_order_acq_rel);
        }
        else
        {
            m_runtime.memory().gs().csr.fetch_and(~0x2000ull, std::memory_order_acq_rel);
        }
        writeGuestU32(m_vsyncFlagAddress, 1u);
        if (m_vsyncTickAddress != 0u)
        {
            const uint32_t physical = m_vsyncTickAddress & 0x1FFFFFFFu;
            if (m_rdram && physical <= PS2_RAM_SIZE - sizeof(uint64_t))
            {
                std::memcpy(m_rdram + physical, &m_vsyncTick, sizeof(m_vsyncTick));
            }
        }
        m_vsyncFlagAddress = 0u;
        m_vsyncTickAddress = 0u;
        completeVSync(m_vsyncTick);
        if (m_gsVSyncCallback != 0u && m_runtime.hasFunction(m_gsVSyncCallback))
        {
            GuestInvocation invocation{};
            invocation.kind = GuestInvocationKind::GsCallback;
            invocation.context.pc = m_gsVSyncCallback;
            SET_GPR_U32(&invocation.context, 4, static_cast<uint32_t>(m_vsyncTick));
            SET_GPR_U32(&invocation.context, 28, m_gsVSyncCallbackGp);
            SET_GPR_U32(&invocation.context, 29, m_gsVSyncCallbackSp);
            SET_GPR_U32(&invocation.context, 31, 0u);
            queueInvocation(std::move(invocation));
        }
        dispatchIrq(false, 2u);
        break;
    case EeEventType::ExternalWake:
        completeExternalWait(event.id, event.value, KE_OK);
        break;
    case EeEventType::VBlankEnd:
        dispatchIrq(false, 3u);
        break;
    case EeEventType::Dmac:
        break;
    case EeEventType::Alarm:
    {
        auto it = m_alarms.find(static_cast<int>(event.id));
        if (it == m_alarms.end())
        {
            break;
        }
        const EeAlarm alarm = it->second;
        m_alarms.erase(it);
        GuestInvocation invocation{};
        invocation.kind = GuestInvocationKind::Alarm;
        invocation.context.pc = alarm.handler;
        SET_GPR_U32(&invocation.context, 4, static_cast<uint32_t>(alarm.id));
        SET_GPR_U32(&invocation.context, 5, static_cast<uint32_t>(alarm.ticks));
        SET_GPR_U32(&invocation.context, 6, alarm.argument);
        SET_GPR_U32(&invocation.context, 28, alarm.gp);
        SET_GPR_U32(&invocation.context, 29, 0u);
        SET_GPR_U32(&invocation.context, 31, 0u);
        queueInvocation(std::move(invocation));
        break;
    }
    }
}

void EeScheduler::finishEventWaiters(EeEventFlag &flag, bool interruptSafe)
{
    for (auto it = flag.waiters.begin(); it != flag.waiters.end();)
    {
        GuestThread *waiter = thread(*it);
        assert(waiter != nullptr);
        const EeEventFlagWait wait = std::get<EeEventFlagWait>(waiter->wait.payload);
        if (!eventCondition(flag.bits, wait.bits, wait.mode))
        {
            ++it;
            continue;
        }
        const uint32_t observed = flag.bits;
        writeGuestU32(wait.resultAddress, observed);
        if ((wait.mode & WEF_CLEAR_ALL) != 0u)
        {
            flag.bits = 0;
        }
        else if ((wait.mode & WEF_CLEAR) != 0u)
        {
            flag.bits &= ~wait.bits;
        }
        it = flag.waiters.erase(it);
        makeReady(*waiter, KE_OK, interruptSafe);
    }
}

bool EeScheduler::eventCondition(uint32_t current, uint32_t requested, uint32_t mode)
{
    return (mode & WEF_OR) != 0u ? (current & requested) != 0u
                                 : (current & requested) == requested;
}

int EeScheduler::waitObjectId(const EeWaitState &wait)
{
    switch (wait.reason)
    {
    case EeWaitReason::Semaphore:
        return std::get<EeSemaphoreWait>(wait.payload).id;
    case EeWaitReason::EventFlag:
        return std::get<EeEventFlagWait>(wait.payload).id;
    default:
        return 0;
    }
}

void EeScheduler::writeGuestU32(uint32_t address, uint32_t value)
{
    if (address == 0u)
    {
        return;
    }
    const uint32_t physical = address & 0x1FFFFFFFu;
    if (!m_rdram || physical > PS2_RAM_SIZE - sizeof(value))
    {
        return;
    }
    std::memcpy(m_rdram + physical, &value, sizeof(value));
}

void EeScheduler::waitForEvent()
{
    std::unique_lock lock(m_eventMutex);
    if (!m_events.empty() || m_stopRequested.load(std::memory_order_acquire))
    {
        return;
    }
    const uint64_t timerCycles = m_runtime.memory().cyclesUntilNextEeTimerInterrupt();
    const bool hasTimerDeadline = timerCycles != std::numeric_limits<uint64_t>::max();
    if (m_deadlines.empty() && !hasTimerDeadline)
    {
        m_eventCv.wait(lock, [this]()
                       { return !m_events.empty() || m_stopRequested.load(std::memory_order_acquire); });
        return;
    }

    uint64_t deadlineCycle = 0u;
    auto hostDeadline = std::chrono::steady_clock::time_point::max();
    if (!m_deadlines.empty())
    {
        const auto next = std::min_element(m_deadlines.begin(), m_deadlines.end(),
                                           [](const ScheduledEvent &left, const ScheduledEvent &right)
                                           {
                                               if (left.deadlineCycle != right.deadlineCycle)
                                               {
                                                   return left.deadlineCycle < right.deadlineCycle;
                                               }
                                               return left.sequence < right.sequence;
                                           });
        deadlineCycle = next->deadlineCycle;
        hostDeadline = next->hostDeadline;
    }
    if (hasTimerDeadline)
    {
        const auto timerHostDeadline = std::chrono::steady_clock::now() + eeCyclesToHostDuration(timerCycles);
        if (timerHostDeadline < hostDeadline)
        {
            deadlineCycle = m_eeCycle + timerCycles * kEeSpeed;
            hostDeadline = timerHostDeadline;
        }
    }

    // A slice of the wait (kIdleSlice); the scheduler loop comes back for the next one after looking at what this one
    // brought. Guest time is handed out as host time goes by, so that it reaches the deadline when the host does.
    const auto begin = std::chrono::steady_clock::now();
    const uint64_t remaining = deadlineCycle > m_eeCycle ? deadlineCycle - m_eeCycle : 0u;
    const bool slice = kIdleSlice.count() != 0 && hostDeadline - begin > kIdleSlice + kIdleSlice / 2;
    const auto woken = [this]() { return !m_events.empty() || m_stopRequested.load(std::memory_order_acquire); };
    const bool signaled = slice ? ps2x_wait::waitUntil(m_eventCv, lock, ps2x_wait::deadline(begin + kIdleSlice), woken)
                                : m_eventCv.wait_until(lock, ps2x_wait::deadline(hostDeadline), woken);
    lock.unlock();
    if (ps2x_hitch::enabled())
    {
        const uint64_t spent = ps2x_hitch::nsSince(begin);
        g_hitch.idle += spent;
        if (const GuestThread *main = thread(kMainThreadId))
            g_hitchIdle[{int(main->wait.reason), waitObjectId(main->wait)}] += spent;
    }
    if (signaled)
        return;

    uint64_t elapsed = remaining;
    if (slice)
    {
        const std::chrono::duration<double> waited = std::chrono::steady_clock::now() - begin, whole = hostDeadline - begin;
        elapsed = static_cast<uint64_t>(double(remaining) * std::min(1.0, waited / whole));
    }
    m_idleCycles += elapsed;
    if (elapsed > 0u)
        accountCharged(elapsed);
    if (!slice || m_eeCycle >= deadlineCycle)
    {
        m_checkpointPending.store(true, std::memory_order_release);
        invalidateFastLimit();
    }
}

void EeScheduler::scheduleEvent(uint64_t deadlineCycle,
                                std::chrono::steady_clock::time_point hostDeadline,
                                EeEvent event)
{
    {
        std::lock_guard lock(m_eventMutex);
        m_deadlines.push_back(ScheduledEvent{deadlineCycle, hostDeadline, event, ++m_eventSequence});
        updateNextDeadline();
    }
    m_eventCv.notify_one();
}

void EeScheduler::updateNextDeadline()
{
    if (m_deadlines.empty())
    {
        m_nextDeadlineCycle.store(0u, std::memory_order_release);
        invalidateFastLimit();
        return;
    }
    const auto it = std::min_element(m_deadlines.begin(), m_deadlines.end(),
                                     [](const ScheduledEvent &left, const ScheduledEvent &right)
                                     {
                                         if (left.deadlineCycle != right.deadlineCycle)
                                         {
                                             return left.deadlineCycle < right.deadlineCycle;
                                         }
                                         return left.sequence < right.sequence;
                                     });
    m_nextDeadlineCycle.store(it->deadlineCycle, std::memory_order_release);
    invalidateFastLimit();
}

bool EeScheduler::hasReadyAtOrAbovePriority(int priority) const
{
    const int last = std::clamp(priority, 0, kPriorityCount - 1);
    for (int p = 0; p <= last; ++p)
    {
        if (!m_readyQueues[static_cast<size_t>(p)].empty())
        {
            return true;
        }
    }
    return false;
}

void EeScheduler::renewTimeSlice()
{
    m_sliceEndCycle = m_eeCycle + kTimeSliceCycles;
    invalidateFastLimit();
    m_timeSliceExpired = false;
}

void EeScheduler::copyMainContextToRuntime()
{
    const GuestThread *main = thread(kMainThreadId);
    if (main)
    {
        m_runtime.m_cpuContext = main->context;
    }
}

void EeScheduler::publishDebugContext(const R5900Context &context)
{
    m_runtime.m_debugPc.store(context.pc, std::memory_order_relaxed);
    m_runtime.m_debugRa.store(getRegU32(&context, 31), std::memory_order_relaxed);
    m_runtime.m_debugSp.store(getRegU32(&context, 29), std::memory_order_relaxed);
    m_runtime.m_debugGp.store(getRegU32(&context, 28), std::memory_order_relaxed);
}

void EeScheduler::publishIdleDebugContext()
{
    // Temporary IRQ/RPC/alarm invocations deliberately return to PC=0. Once
    // the scheduler is idle, show a real EE thread context instead of leaving
    // the debugger pinned to that completed dispatcher frame.
    const GuestThread *selected = thread(kMainThreadId);
    if (!selected)
    {
        for (const auto &[id, candidate] : m_threads)
        {
            if (id > 0 && candidate.status != EeThreadStatus::Dormant)
            {
                selected = &candidate;
                break;
            }
        }
    }

    if (selected)
    {
        publishDebugContext(selected->activeContext());
    }
}
