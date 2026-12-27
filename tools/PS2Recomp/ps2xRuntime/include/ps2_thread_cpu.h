// CPU time of the runtime's threads (game, IOP, VU1, GS, window), written to the log every few seconds:
// "[cpu] GameThread 95% IOP 80% ..." (percent of one core over the interval). Shows where a slow machine spends its
// time without a profiler (Windows players send their log).
#pragma once
#include <atomic>
#include <cstdint>
#include <string>
#include <vector>

namespace ps2x_thread_cpu
{
    // Called by a thread once, with its name.
    void registerCurrent(const char *name);
    // Nanoseconds each registered thread has run (the hitch log: was a slow stage working, or waiting for a core?).
    // Fine-grained on Windows only; elsewhere as fine as the system's own count.
    std::vector<uint64_t> ranNs();
    // " GS 2.1 VIF1/VU1 0.3 ...": milliseconds run between two of the above.
    std::string ranBetween(const std::vector<uint64_t> &from, const std::vector<uint64_t> &to);
    // Diagnostics, Windows only: whenever `beat` stays the same for `ms`, prints where each registered thread is (module +
    // offset, innermost first). A stop in which no thread runs leaves no other trace.
    void watchStalls(const std::atomic<uint64_t> &beat, double ms);
    // Called often (the window loop); prints when PS2X_CPU_REPORT seconds passed (default 5, 0 = never).
    void reportIfDue();
}
