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

// Function: sub_003213C0
// Address: 0x3213c0 - 0x3213d0
void sub_003213C0_0x3213c0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_003213C0_0x3213c0");
#endif

    switch (ctx->pc) {
        case 0x3213c8u: goto label_3213c8;
        default: break;
    }

    PS2X_PC(0x3213c0u);

    // 0x3213c0: 0x2403004a  addiu       $v1, $zero, 0x4A
    PS2X_PC(0x3213c0u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 74));
    // 0x3213c4: 0xc  syscall     0
    PS2X_PC(0x3213c4u);
    PS2X_PC_SYNC(0x3213C8u);
runtime->handleSyscall(rdram, ctx, 0x0u);
label_3213c8:
    // 0x3213c8: 0x3e00008  jr          $ra
    PS2X_PC(0x3213C8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x3213C8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x3213D0u);
}
