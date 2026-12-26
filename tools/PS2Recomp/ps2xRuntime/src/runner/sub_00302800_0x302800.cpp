#include <stdexcept>
#include "ps2_runtime_macros.h"
#include "ps2_runtime.h"
#include <ps2_recompiled_functions.h>
#include <ps2_recompiled_stubs.h>

#include "ps2_syscalls.h"
#include "ps2_stubs.h"

#ifdef PS2_FUNCTION_LOG_TRACKER
#include "ps2_log.h"
#endif

// Function: sub_00302800
// Address: 0x302800 - 0x302808
void sub_00302800_0x302800(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00302800_0x302800");
#endif

    PS2X_PC(0x302800u);

    // 0x302800: 0x80c0180  j           func_300600
    PS2X_PC(0x302800u);
    PS2X_PC_SYNC(0x300600u);
    if (!runtime->dispatchGuestBranch(rdram, ctx, 0x300600u, 0x302800u, 0x0u, PS2Runtime::GuestBranchKind::DirectJump, "J")) {
        return;
    }
    PS2X_PC_SYNC(0x302808u);
}
