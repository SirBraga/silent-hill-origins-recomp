#include "ps2_thread_cpu.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <thread>
#include <string>
#include <vector>

extern std::atomic<uint64_t> g_ps2xVu1RunNs, g_ps2xGifSubmitNs; // ps2_memory.cpp

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <intrin.h>
#elif defined(__APPLE__)
#include <mach/mach.h>
#elif defined(__linux__)
#include <pthread.h>
#include <time.h>
#endif

namespace ps2x_thread_cpu
{
    namespace
    {
        struct Entry
        {
            std::string name;
#if defined(_WIN32)
            HANDLE handle = nullptr;
#elif defined(__APPLE__)
            mach_port_t port = MACH_PORT_NULL;
#elif defined(__linux__)
            clockid_t clock{};
#endif
            double last = 0.0;
        };
        std::mutex g_lock;
        std::vector<Entry> g_threads;

        // Seconds of CPU the thread used so far.
        double cpuSeconds(const Entry &e)
        {
#if defined(_WIN32)
            FILETIME created, exited, kernel, user;
            if (!GetThreadTimes(e.handle, &created, &exited, &kernel, &user))
                return e.last;
            const auto ticks = [](const FILETIME &f) { return (double(f.dwHighDateTime) * 4294967296.0 + double(f.dwLowDateTime)) * 1e-7; };
            return ticks(kernel) + ticks(user);
#elif defined(__APPLE__)
            thread_basic_info_data_t info{};
            mach_msg_type_number_t count = THREAD_BASIC_INFO_COUNT;
            if (thread_info(e.port, THREAD_BASIC_INFO, reinterpret_cast<thread_info_t>(&info), &count) != KERN_SUCCESS)
                return e.last;
            return double(info.user_time.seconds + info.system_time.seconds) + double(info.user_time.microseconds + info.system_time.microseconds) * 1e-6;
#elif defined(__linux__)
            timespec ts{};
            if (clock_gettime(e.clock, &ts) != 0)
                return e.last;
            return double(ts.tv_sec) + double(ts.tv_nsec) * 1e-9;
#else
            return 0.0;
#endif
        }
    }

    namespace
    {
#if defined(_WIN32)
        // Thread cycle counts run at the rate of the time stamp counter.
        double nsPerCycle()
        {
            static const double value = []
            {
                const auto begin = std::chrono::steady_clock::now();
                const uint64_t cycles = __rdtsc();
                Sleep(20);
                return double(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - begin).count()) / double(__rdtsc() - cycles);
            }();
            return value;
        }
#endif
    }

    std::vector<uint64_t> ranNs()
    {
        std::vector<uint64_t> ran;
        std::lock_guard<std::mutex> lock(g_lock);
        for (const Entry &e : g_threads)
        {
#if defined(_WIN32)
            ULONG64 cycles = 0;
            QueryThreadCycleTime(e.handle, &cycles);
            ran.push_back(uint64_t(double(cycles) * nsPerCycle()));
#else
            ran.push_back(uint64_t(cpuSeconds(e) * 1e9));
#endif
        }
        return ran;
    }

    std::string ranBetween(const std::vector<uint64_t> &from, const std::vector<uint64_t> &to)
    {
        std::string line;
        std::lock_guard<std::mutex> lock(g_lock);
        for (size_t i = 0; i < from.size() && i < to.size() && i < g_threads.size(); ++i)
        {
            char one[64];
            std::snprintf(one, sizeof one, " %s %.1f", g_threads[i].name.c_str(), double(to[i] - from[i]) * 1e-6);
            line += one;
        }
        return line;
    }

    void registerCurrent(const char *name)
    {
        Entry e;
        e.name = name;
#if defined(_WIN32)
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &e.handle, THREAD_QUERY_LIMITED_INFORMATION | THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, 0);
#elif defined(__APPLE__)
        e.port = mach_thread_self();
#elif defined(__linux__)
        pthread_getcpuclockid(pthread_self(), &e.clock);
#endif
        e.last = cpuSeconds(e);
        std::lock_guard<std::mutex> lock(g_lock);
        g_threads.push_back(std::move(e));
    }

    void watchStalls(const std::atomic<uint64_t> &beat, double ms)
    {
#if defined(_WIN32) && (defined(_M_X64) || defined(__x86_64__))
        std::thread([&beat, ms]
        {
            constexpr int kDeepest = 24;
            uint64_t seen = beat.load();
            auto since = std::chrono::steady_clock::now();
            bool told = false;
            for (int left = 60; left > 0;)
            {
                Sleep(5);
                const auto now = std::chrono::steady_clock::now();
                if (const uint64_t value = beat.load(); value != seen)
                {
                    if (told)
                        std::fprintf(stderr, "[stall]   over after %.1f ms\n", std::chrono::duration<double, std::milli>(now - since).count());
                    seen = value;
                    since = now;
                    told = false;
                }
                if (told || seen == 0u || std::chrono::duration<double, std::milli>(now - since).count() < ms)
                    continue;
                told = true;
                --left;
                std::string report;
                {
                    std::lock_guard<std::mutex> lock(g_lock);
                    for (const Entry &e : g_threads)
                    {
                        // Nothing may be allocated or printed while the thread is stopped: it may hold that very lock.
                        DWORD64 at[kDeepest];
                        int depth = 0;
                        if (SuspendThread(e.handle) == DWORD(-1))
                            continue;
                        CONTEXT c{};
                        c.ContextFlags = CONTEXT_FULL;
                        if (GetThreadContext(e.handle, &c))
                            while (depth < kDeepest && c.Rip != 0u)
                            {
                                at[depth++] = c.Rip;
                                DWORD64 base = 0, frame = 0;
                                void *data = nullptr;
                                if (const PRUNTIME_FUNCTION f = RtlLookupFunctionEntry(c.Rip, &base, nullptr))
                                    RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, c.Rip, f, &c, &data, &frame, nullptr);
                                else
                                {
                                    c.Rip = *reinterpret_cast<const DWORD64 *>(c.Rsp);
                                    c.Rsp += 8u;
                                }
                            }
                        ResumeThread(e.handle);
                        std::string line = "[stall]   " + e.name + ":";
                        for (int i = 0; i < depth; ++i)
                        {
                            HMODULE module = nullptr;
                            char path[MAX_PATH] = "?", one[MAX_PATH + 24];
                            if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<const char *>(at[i]), &module))
                                GetModuleFileNameA(module, path, MAX_PATH - 1);
                            const std::string full(path);
                            std::snprintf(one, sizeof one, " %s+0x%llx", full.substr(full.find_last_of('\\') + 1u).c_str(), static_cast<unsigned long long>(at[i] - reinterpret_cast<DWORD64>(module)));
                            line += one;
                        }
                        report += line + "\n";
                    }
                }
                // Printed without the lock: with the disc busy the log itself may take its time, and the game asks for that lock.
                std::fprintf(stderr, "[stall] nothing for %.0f ms\n%s", ms, report.c_str());
            }
        }).detach();
#else
        (void)beat;
        (void)ms;
#endif
    }

    void reportIfDue()
    {
        static const double interval = [] { const char *v = std::getenv("PS2X_CPU_REPORT"); return v ? std::atof(v) : 5.0; }();
        if (interval <= 0.0)
            return;
        using clock = std::chrono::steady_clock;
        static clock::time_point last = clock::now();
        const clock::time_point now = clock::now();
        const double elapsed = std::chrono::duration<double>(now - last).count();
        if (elapsed < interval)
            return;
        last = now;
        std::string line = "[cpu]";
        std::lock_guard<std::mutex> lock(g_lock);
        for (Entry &e : g_threads)
        {
            const double used = cpuSeconds(e);
            char part[64];
            std::snprintf(part, sizeof part, " %s %.0f%%", e.name.c_str(), (used - e.last) / elapsed * 100.0);
            line += part;
            e.last = used;
        }
        // Of the VIF1/VU1 thread: VU1 microprograms (XGKICKs included) and the GS front end (any path).
        const double vu1 = double(g_ps2xVu1RunNs.exchange(0)) * 1e-9, gif = double(g_ps2xGifSubmitNs.exchange(0)) * 1e-9;
        char split[96];
        std::snprintf(split, sizeof split, " [VU1 programs %.0f%%, GS front end %.0f%%]", vu1 / elapsed * 100.0, gif / elapsed * 100.0);
        std::fprintf(stderr, "%s%s (of one core, over %.1f s)\n", line.c_str(), split, elapsed);
    }
}
