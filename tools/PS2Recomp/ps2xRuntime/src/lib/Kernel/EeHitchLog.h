// PS2X_EE_HITCH_LOG=<ms>: one line for every stretch longer than <ms> without a new frame, and one every 2 s while
// the disc is being read, with where the game thread's time went (diagnostics; off by default).
//   work: running the game's code; idle: every EE thread asleep (and what the main thread waits for);
//   pace: ahead of the clock, waiting for the vertical blank; vif1/iop: waiting for those threads;
//   game code: where the game was at each vertical blank of the stretch, a sample of its guest time;
//   sif: commands from the IOP and how long they sat queued before the EE took them; disc: host reads.
//
// PS2X_SIMULATE_DISC_MS=<ms>: added to every host read of the disc, to stand in for a cold hard disk.
#pragma once
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <thread>

namespace ps2x_hitch
{
    inline double thresholdMs()
    {
        static const double value = []
        {
            const char *v = std::getenv("PS2X_EE_HITCH_LOG");
            return v ? std::atof(v) : 0.0;
        }();
        return value;
    }
    inline bool enabled() { return thresholdMs() > 0.0; }

    inline uint64_t nowNs()
    {
        return uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
    }

    inline uint64_t nsSince(std::chrono::steady_clock::time_point begin)
    {
        return uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - begin).count());
    }

    inline std::atomic<uint64_t> discReads{0}, discBytes{0}, discNs{0};
    inline std::atomic<uint64_t> sifOldestNs{0}, sifCount{0}, sifNs{0};

    inline void sifQueued()
    {
        uint64_t none = 0u;
        if (enabled())
            sifOldestNs.compare_exchange_strong(none, nowNs(), std::memory_order_relaxed);
    }

    inline void sifTaken()
    {
        if (!enabled())
            return;
        if (const uint64_t since = sifOldestNs.exchange(0u, std::memory_order_relaxed))
        {
            const uint64_t waited = nowNs() - since;
            sifCount.fetch_add(1u, std::memory_order_relaxed);
            sifNs.fetch_add(waited, std::memory_order_relaxed);
        }
    }

    struct DiscTimer
    {
        uint64_t begin = enabled() ? nowNs() : 0u;
        size_t bytes;
        explicit DiscTimer(size_t size) : bytes(size) {}
        ~DiscTimer()
        {
            static const char *const slow = std::getenv("PS2X_SIMULATE_DISC_MS");
            if (slow)
                std::this_thread::sleep_for(std::chrono::duration<double, std::milli>(std::atof(slow)));
            if (begin == 0u)
                return;
            const uint64_t took = nowNs() - begin;
            discReads.fetch_add(1u, std::memory_order_relaxed);
            discBytes.fetch_add(bytes, std::memory_order_relaxed);
            discNs.fetch_add(took, std::memory_order_relaxed);
        }
    };
}
