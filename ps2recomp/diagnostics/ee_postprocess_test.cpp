// Differential test of ee_postprocess.py: runs the generated code of each function before and after the conversion on
// the same random registers and memory, entering at every address it can be resumed at, and compares everything the
// rest of the program can see: registers, program counter and memory at the end and at every call, checkpoint, system
// call and slow memory access on the way (their results are pseudo-random and the same for both).
// Built and run by ee_postprocess_test.py, which writes the table of functions. EE_TEST_INJECT=1 plants a difference in
// every other function, to see that it is reported; EE_TEST_VERBOSE=1 names each function as it runs.
#include <memory>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>
#include <functional>
#include <map>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#define private public
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#undef private
#include <cstdio>
#include <csetjmp>
#include <windows.h>

struct Case { const char *name; PS2Runtime::RecompiledFunction before, after; const uint32_t *entries; uint32_t count; };
extern const Case g_cases[];
extern const uint32_t g_caseCount;

extern const uint32_t g_ps2RecompiledFunctionTableBase = 0x100000u;
extern const uint32_t g_ps2RecompiledFunctionTableEnd = 0x329f24u;
extern const uint32_t g_ps2RecompiledFunctionTableSlotCount = 567241u;
PS2Runtime::RecompiledFunction g_ps2RecompiledFunctionTable[567241u] = {};
uint64_t g_ps2xGuestTransferSequence = 0;
const bool g_ps2xDirectCallInline = true;

namespace
{
    uint64_t mix(uint64_t h, uint64_t v) { h = (h ^ v) * 0x9E3779B97F4A7C15ull; return h ^ (h >> 29); }
    struct Rng
    {
        uint64_t s;
        uint64_t next() { s += 0x9E3779B97F4A7C15ull; uint64_t z = s; z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull; z = (z ^ (z >> 27)) * 0x94D049BB133111EBull; return z ^ (z >> 31); }
        uint32_t below(uint32_t n) { return uint32_t(next() % n); }
    };

    constexpr size_t kPage = 4096;
    uint8_t *g_ram = nullptr;
    std::vector<uint8_t> g_pristine;
    Rng g_rng{1};
    struct Event
    {
        char kind;
        uint32_t a, b;
        uint64_t hash;
        bool operator==(const Event &) const = default;
    };
    std::vector<Event> g_events;
    std::vector<uint8_t> g_contexts; // the context at each event, to name what differs
    int g_budget = 0;
    // A function let loose on random values can run for a very long time: both sides stop at the same event.
    constexpr size_t kMaxEvents = 4000;
    std::jmp_buf g_stop;
    void stopIfTooLong()
    {
        if (g_events.size() >= kMaxEvents)
            std::longjmp(g_stop, 1);
    }

    // With two NaN operands the sum or product takes the payload of either one, as the host compiler happens to order
    // them. A function that differs is tried again on values that are not NaN when read as floats.
    bool g_noNan = false;

    uint32_t randomWord(Rng &r)
    {
        switch (r.below(8))
        {
        case 0: return r.below(16);
        case 1: return g_noNan ? 0xC0000000u + r.below(300) : 0u - r.below(300);
        case 2: { float f = float(int(r.below(20001)) - 10000) / 64.0f; uint32_t b; std::memcpy(&b, &f, 4); return b; }
        case 3:
        {
            const uint32_t b = uint32_t(r.next());
            return g_noNan && (b & 0x7F800000u) == 0x7F800000u ? b ^ 0x00800000u : b;
        }
        default: return 0x00400000u + (r.below(0x00B00000u) & ~15u);
        }
    }

    std::vector<uint32_t> dirtyPages()
    {
        static void *pages[8192];
        ULONG_PTR n = 8192;
        DWORD g = 0;
        GetWriteWatch(0, g_ram, PS2_RAM_SIZE, pages, &n, &g);
        std::vector<uint32_t> r(n);
        for (size_t i = 0; i < n; ++i)
            r[i] = uint32_t((uint8_t *)pages[i] - g_ram);
        return r;
    }
    uint64_t hashMemory()
    {
        uint64_t h = 0;
        for (uint32_t p : dirtyPages())
        {
            if (std::memcmp(g_ram + p, g_pristine.data() + p, kPage) == 0)
                continue;
            h = mix(h, p);
            const uint64_t *q = (const uint64_t *)(g_ram + p), *o = (const uint64_t *)(g_pristine.data() + p);
            for (size_t i = 0; i < kPage / 8; ++i)
                if (q[i] != o[i])
                    h = mix(mix(h, i), q[i]);
        }
        return h;
    }
    // Hashing every page written so far is most of the time of a long run: after a while, only now and then.
    uint64_t eventMemory() { return g_events.size() < 300 || g_events.size() % 100 == 0 ? hashMemory() : 0; }
    // The bookkeeping of delay slots is left out: only a slow access can look at it, and records it itself.
    uint64_t hashContext(const R5900Context *ctx)
    {
        alignas(16) static uint8_t copy[sizeof(R5900Context)];
        std::memcpy(copy, ctx, sizeof(copy));
        R5900Context *c = (R5900Context *)copy;
        c->in_delay_slot = false;
        c->branch_pc = 0;
        uint64_t h = 0;
        for (size_t i = 0; i + 8 <= sizeof(copy); i += 8)
            h = mix(h, *(const uint64_t *)(copy + i));
        return h;
    }
    void record(char kind, uint32_t a, uint32_t b, const R5900Context *ctx)
    {
        g_events.push_back({kind, a, b, mix(hashContext(ctx), eventMemory())});
        g_contexts.resize(g_events.size() * sizeof(R5900Context));
        std::memcpy(&g_contexts[g_contexts.size() - sizeof(R5900Context)], ctx, sizeof(R5900Context));
        stopIfTooLong();
    }
    // What an opaque callee does: new values in some registers and in memory.
    void clobber(uint8_t *rdram, R5900Context *ctx)
    {
        for (int n = 0; n < 6; ++n)
        {
            const uint64_t v = uint64_t(int64_t(int32_t(randomWord(g_rng))));
            std::memcpy(&ctx->r[2 + g_rng.below(14)], &v, 8);
        }
        ctx->f[g_rng.below(20)] = float(int(g_rng.below(2000)) - 1000) / 8.0f;
        const uint32_t v = randomWord(g_rng);
        std::memcpy(rdram + 0x00400000u + (g_rng.below(0x00B00000u) & ~3u), &v, 4);
    }
    void guestCallee(uint8_t *rdram, R5900Context *ctx, PS2Runtime *)
    {
        record('C', ctx->pc, 0, ctx);
        clobber(rdram, ctx);
        if (--g_budget < 0)
        {
            ++g_ps2xGuestTransferSequence;
            return;
        }
        const uint32_t how = g_rng.below(20);
        if (how == 0)
            ctx->pc += 8;
        else if (how != 1) // 1: leaves the program counter alone
            ctx->pc = GPR_U32(ctx, 31);
    }
}

void ee_test_callee(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) { guestCallee(rdram, ctx, runtime); }

#define SLOW(bits, type, value)                                                                                         \
    type ps2xSlowRead##bits(uint8_t *, R5900Context *ctx, PS2Runtime *, uint32_t addr, uint32_t pc, uint32_t branchPc)  \
    {                                                                                                                   \
        if (pc) ctx->pc = pc; else branchPc = ctx->in_delay_slot ? ctx->branch_pc : 0u;                                 \
        record('r', addr, branchPc, ctx);                                                                               \
        const uint64_t v = randomWord(g_rng);                                                                           \
        return value;                                                                                                   \
    }                                                                                                                   \
    void ps2xSlowWrite##bits(uint8_t *, R5900Context *ctx, PS2Runtime *, uint32_t addr, type value_, uint32_t pc, uint32_t branchPc) \
    {                                                                                                                   \
        if (pc) ctx->pc = pc; else branchPc = ctx->in_delay_slot ? ctx->branch_pc : 0u;                                 \
        record('w', addr, branchPc, ctx);                                                                               \
        uint64_t q[2]{};                                                                                                \
        std::memcpy(q, &value_, sizeof(value_));                                                                        \
        g_events.push_back({'v', 0, 0, mix(q[0], q[1])});                                                               \
    }
SLOW(8, uint8_t, uint8_t(v))
SLOW(16, uint16_t, uint16_t(v))
SLOW(32, uint32_t, uint32_t(v))
SLOW(64, uint64_t, v)
SLOW(128, __m128i, _mm_set1_epi64x(int64_t(v)))

bool EeScheduler::checkpointDueCharged(uint64_t charged) noexcept
{
    m_eeCycle += charged;
    m_fastLimitCycle.store(m_eeCycle + 32u * (1u + g_rng.below(6)));
    g_events.push_back({'c', uint32_t(m_eeCycle), 0, eventMemory()});
    stopIfTooLong();
    return --g_budget < 0 || g_rng.below(12) == 0;
}
// As in ps2_runtime.cpp.
bool PS2Runtime::eeCheckpointDue(uint32_t cycles) noexcept
{
    const bool due = m_eeScheduler->checkpointDueFast(cycles);
    if (due)
        ++g_ps2xGuestTransferSequence;
    return due;
}
bool ps2xEeCheckpointSlow(PS2Runtime *runtime, uint8_t *, R5900Context *, uint32_t cycles) noexcept { return runtime->eeCheckpointDue(cycles); }
bool PS2Runtime::dispatchGuestBranch(uint8_t *rdram, R5900Context *ctx, uint32_t target, uint32_t source, uint32_t next, GuestBranchKind kind, const char *)
{
    record('d', target, source ^ (uint32_t(kind) << 28), ctx);
    clobber(rdram, ctx);
    const bool back = --g_budget >= 0 && g_rng.below(12) != 0;
    ctx->pc = back ? next : target;
    return back;
}
#define OPAQUE_CALL(kind, ...) { record(kind, __VA_ARGS__, ctx); clobber(rdram, ctx); }
void PS2Runtime::handleSyscall(uint8_t *rdram, R5900Context *ctx) OPAQUE_CALL('s', 0, 0)
void PS2Runtime::handleSyscall(uint8_t *rdram, R5900Context *ctx, uint32_t id) OPAQUE_CALL('s', id, 0)
void PS2Runtime::handleBreak(uint8_t *rdram, R5900Context *ctx) OPAQUE_CALL('b', 0, 0)
void PS2Runtime::handleTrap(uint8_t *rdram, R5900Context *ctx) OPAQUE_CALL('t', 0, 0)
void PS2Runtime::executeVU0Microprogram(uint8_t *rdram, R5900Context *ctx, uint32_t address) OPAQUE_CALL('u', address, 0)
void PS2Runtime::SignalException(R5900Context *ctx, PS2Exception e) { record('x', uint32_t(e), 0, ctx); }
void PS2Runtime::clearLLBit(R5900Context *ctx) { record('l', 0, 0, ctx); ctx->llbit = 0; }
uint32_t PS2Runtime::Load32(uint8_t *, R5900Context *ctx, uint32_t a) { record('L', a, 4, ctx); return randomWord(g_rng); }
uint64_t PS2Runtime::Load64(uint8_t *, R5900Context *ctx, uint32_t a) { record('L', a, 8, ctx); return g_rng.next(); }
void PS2Runtime::Store32(uint8_t *, R5900Context *ctx, uint32_t a, uint32_t v) { record('S', a, v, ctx); }
void PS2Runtime::Store64(uint8_t *, R5900Context *ctx, uint32_t a, uint64_t v) { record('S', a, uint32_t(v ^ (v >> 32)), ctx); }

void fillMemory(bool noNan)
{
    g_noNan = noNan;
    Rng fill{77};
    for (size_t i = 0; i < PS2_RAM_SIZE; i += 4)
    {
        const uint32_t v = randomWord(fill);
        std::memcpy(&g_pristine[i], &v, 4);
    }
    std::memcpy(g_ram, g_pristine.data(), PS2_RAM_SIZE);
    ResetWriteWatch(g_ram, PS2_RAM_SIZE);
}

int main(int argc, char **argv)
{
    uint32_t repeat = argc > 1 ? uint32_t(std::atoi(argv[1])) : 24;
    const uint32_t part = argc > 3 ? uint32_t(std::atoi(argv[2])) : 0, parts = argc > 3 ? uint32_t(std::atoi(argv[3])) : 1;
    const char *seedText = std::getenv("EE_TEST_SEED");
    const uint64_t base = seedText ? std::strtoull(seedText, nullptr, 10) * 0xD6E8FEB86659FD93ull : 0u;
    const bool inject = std::getenv("EE_TEST_INJECT") != nullptr; // proves that a difference is noticed
    g_ram = (uint8_t *)VirtualAlloc(nullptr, PS2_RAM_SIZE + 65536, MEM_RESERVE | MEM_COMMIT | MEM_WRITE_WATCH, PAGE_READWRITE);
    g_pristine.resize(PS2_RAM_SIZE);
    for (auto &f : g_ps2RecompiledFunctionTable)
        f = guestCallee;

    PS2Runtime *runtime = (PS2Runtime *)calloc(1, sizeof(PS2Runtime) + 64);
    EeScheduler *scheduler = (EeScheduler *)calloc(1, sizeof(EeScheduler) + 64);
    std::memcpy((void *)&runtime->m_eeScheduler, &scheduler, sizeof(scheduler));
    scheduler->m_cycleScaleQ8 = 256u;
    _mm_setcsr(_mm_getcsr() | 0x6000u | 0x8040u); // as the game thread: toward zero, denormals as zero

    uint64_t runs = 0, events = 0, wrote = 0, bad = 0, slow = 0, calls = 0, functions = 0;
    std::printf("context: f at +%zu, in_delay_slot at +%zu, branch_pc at +%zu\n", offsetof(R5900Context, f), offsetof(R5900Context, in_delay_slot), offsetof(R5900Context, branch_pc));
    std::vector<uint32_t> again, all;
    for (uint32_t i = part; i < g_caseCount; i += parts)
        all.push_back(i);
    for (int pass = 0; pass < 2; ++pass)
    {
        fillMemory(pass == 1);
        for (uint32_t i : pass ? again : all)
        {
            const Case &c = g_cases[i];
            if (std::getenv("EE_TEST_VERBOSE"))
                std::fprintf(stderr, "%d %s\n", pass, c.name);
            uint32_t failures = 0;
            for (uint32_t e = 0; e < c.count; ++e)
                for (uint32_t n = 0, end = e ? std::max(1u, repeat / 8) : repeat; n < end; ++n)
                {
                    const uint64_t seed = mix(mix(i + 1, e), n) ^ base;
                    std::vector<Event> firstEvents;
                    std::vector<uint8_t> firstContexts;
                    alignas(16) uint8_t bytes[2][sizeof(R5900Context)];
                    uint64_t memory[2], cycle[2], sequence[2];
                    for (int side = 0; side < 2; ++side)
                    {
                        R5900Context *ctx = new (bytes[side]) R5900Context();
                        Rng r{seed};
                        for (int k = 1; k < 32; ++k)
                        {
                            const uint32_t w[4] = {randomWord(r), 0, randomWord(r), randomWord(r)};
                            std::memcpy(&ctx->r[k], w, 16);
                            const uint64_t low = r.below(6) ? uint64_t(int64_t(int32_t(w[0]))) : r.next();
                            std::memcpy(&ctx->r[k], &low, 8);
                            ctx->f[k] = float(int(r.below(20001)) - 10000) / 64.0f;
                            ctx->vu0_vf[k] = _mm_set_ps(float(r.below(900)), float(r.below(900)) / 7, -float(r.below(900)), float(r.below(9)));
                        }
                        ctx->fcr31 = r.below(2) ? 0x800000u : 0u;
                        ctx->pc = c.entries[e];
                        g_rng = r;
                        g_budget = 1 + int(r.below(30));
                        g_events.clear();
                        g_contexts.clear();
                        g_ps2xGuestTransferSequence = 0;
                        scheduler->m_eeCycle = 0;
                        scheduler->m_cycleScaleCarry = 0;
                        scheduler->m_fastLimitCycle.store(32u * (1u + r.below(8)));
                        if (setjmp(g_stop) == 0)
                            (side ? c.after : c.before)(g_ram, ctx, runtime);
                        if (inject && side && n == 0 && e == 0 && i % 2 == 0)
                            g_ram[0x500000] ^= 1;
                        ctx->in_delay_slot = false;
                        ctx->branch_pc = 0;
                        memory[side] = hashMemory();
                        cycle[side] = scheduler->m_eeCycle;
                        sequence[side] = g_ps2xGuestTransferSequence;
                        for (uint32_t p : dirtyPages())
                            std::memcpy(g_ram + p, g_pristine.data() + p, kPage);
                        ResetWriteWatch(g_ram, PS2_RAM_SIZE);
                        if (!side)
                        {
                            firstEvents = g_events;
                            firstContexts = g_contexts;
                        }
                    }
                    ++runs;
                    events += g_events.size();
                    wrote += memory[0] != 0;
                    for (const Event &v : g_events)
                    {
                        slow += v.kind == 'r' || v.kind == 'w';
                        calls += v.kind == 'C' || v.kind == 'd';
                    }
                    std::string why;
                    for (size_t k = 0; k < std::max(firstEvents.size(), g_events.size()) && why.empty(); ++k)
                    {
                        char text[160];
                        if (k >= firstEvents.size() || k >= g_events.size())
                            why = "number of events";
                        else if (firstEvents[k] != g_events[k])
                        {
                            const Event &a = firstEvents[k], &b = g_events[k];
                            std::snprintf(text, sizeof(text), "event %zu: %c %x %x %llx, now %c %x %x %llx", k, a.kind, a.a, a.b, a.hash, b.kind, b.a, b.b, b.hash);
                            why = text;
                            const size_t at = k * sizeof(R5900Context);
                            for (size_t w = 0; at + w < std::min(firstContexts.size(), g_contexts.size()) && w < sizeof(R5900Context); w += 4)
                                if (std::memcmp(&firstContexts[at + w], &g_contexts[at + w], 4) != 0)
                                {
                                    uint32_t x, y;
                                    std::memcpy(&x, &firstContexts[at + w], 4);
                                    std::memcpy(&y, &g_contexts[at + w], 4);
                                    std::snprintf(text, sizeof(text), " | +%zu: %x, now %x", w, x, y);
                                    why += text;
                                }
                        }
                    }
                    if (why.empty() && memory[0] != memory[1]) why = "memory";
                    if (why.empty() && (cycle[0] != cycle[1] || sequence[0] != sequence[1])) why = "cycles";
                    if (why.empty())
                        for (size_t k = 0; k < sizeof(R5900Context); ++k)
                            if (bytes[0][k] != bytes[1][k])
                            {
                                why = "context byte " + std::to_string(k);
                                break;
                            }
                    if (!why.empty())
                    {
                        if (++failures == 1 && pass == 0)
                            again.push_back(i);
                        else if (failures == 1 && ++bad <= 40)
                            std::printf("DIFF %s entry %x run %u: %s\n", c.name, c.entries[e], n, why.c_str());
                    }
                }
            functions += pass == 0;
        }
        repeat *= 4;
    }
    for (uint32_t i : again)
        std::printf("KEEP %s\n", g_cases[i].name); // to be left as generated
    std::printf("%llu functions, %llu runs, %llu events (%llu calls, %llu slow accesses), %llu runs wrote memory: %zu functions differ only in the payload of a NaN, %llu functions differ\n",
                functions, runs, events, calls, slow, wrote, again.size() - size_t(bad), bad);
    return bad != 0;
}
