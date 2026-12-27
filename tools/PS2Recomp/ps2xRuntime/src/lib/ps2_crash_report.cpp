#include "runtime/ps2_crash_report.h"

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <cstring>

namespace
{
    // "module+0xoffset" of an address inside the code of a loaded module. No allocation: the heap may be what broke.
    bool place(uintptr_t address, char (&out)[MAX_PATH + 24])
    {
        MEMORY_BASIC_INFORMATION info{};
        if (!VirtualQuery(reinterpret_cast<void *>(address), &info, sizeof(info)) || info.State != MEM_COMMIT || info.Type != MEM_IMAGE ||
            !(info.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)))
            return false;
        char path[MAX_PATH] = {};
        GetModuleFileNameA(static_cast<HMODULE>(info.AllocationBase), path, MAX_PATH - 1);
        const char *name = std::strrchr(path, '\\');
        std::snprintf(out, sizeof(out), "%s+0x%llx", name ? name + 1 : path, static_cast<unsigned long long>(address - reinterpret_cast<uintptr_t>(info.AllocationBase)));
        return true;
    }

    LONG WINAPI report(EXCEPTION_POINTERS *exception)
    {
        static LONG once = 0;
        if (InterlockedExchange(&once, 1) != 0)
            return EXCEPTION_CONTINUE_SEARCH;
        const EXCEPTION_RECORD &record = *exception->ExceptionRecord;
        char where[MAX_PATH + 24];
        if (!place(reinterpret_cast<uintptr_t>(record.ExceptionAddress), where))
            std::snprintf(where, sizeof(where), "%p", record.ExceptionAddress);
        wchar_t *thread = nullptr;
        GetThreadDescription(GetCurrentThread(), &thread);
        std::fprintf(stderr, "\n[crash] exception %08lx at %s, access %llu of %llx, thread '%ls' (%lu)\n", record.ExceptionCode, where,
                     static_cast<unsigned long long>(record.NumberParameters > 0 ? record.ExceptionInformation[0] : 0),
                     static_cast<unsigned long long>(record.NumberParameters > 1 ? record.ExceptionInformation[1] : 0), thread ? thread : L"", GetCurrentThreadId());
#if defined(_M_X64) || defined(__x86_64__)
        const CONTEXT &c = *exception->ContextRecord;
        std::fprintf(stderr, "[crash] rax %llx rbx %llx rcx %llx rdx %llx rsi %llx rdi %llx r8 %llx r9 %llx\n", c.Rax, c.Rbx, c.Rcx, c.Rdx, c.Rsi, c.Rdi, c.R8, c.R9);
        const uintptr_t *stack = reinterpret_cast<const uintptr_t *>(c.Rsp & ~uintptr_t(7));
        MEMORY_BASIC_INFORMATION info{};
        if (VirtualQuery(stack, &info, sizeof(info)) && info.State == MEM_COMMIT && !(info.Protect & (PAGE_GUARD | PAGE_NOACCESS)))
        {
            const uintptr_t *const end = reinterpret_cast<const uintptr_t *>(static_cast<const char *>(info.BaseAddress) + info.RegionSize);
            for (unsigned shown = 0, i = 0; shown < 40u && i < 1024u && stack + i < end; ++i)
                if (place(stack[i], where))
                {
                    std::fprintf(stderr, "[crash]   %s\n", where);
                    ++shown;
                }
        }
#endif
        std::fflush(stderr);
        return EXCEPTION_CONTINUE_SEARCH;
    }
}

void ps2xInstallCrashReport() { SetUnhandledExceptionFilter(report); }
#else
void ps2xInstallCrashReport() {}
#endif
