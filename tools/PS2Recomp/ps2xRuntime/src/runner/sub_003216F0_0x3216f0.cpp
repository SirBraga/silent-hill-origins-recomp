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

// Function: sub_003216F0
// Address: 0x3216f0 - 0x321700
void sub_003216F0_0x3216f0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_003216F0_0x3216f0");
#endif

    switch (ctx->pc) {
        case 0x3216f8u: goto label_3216f8;
        default: break;
    }

    PS2X_PC(0x3216f0u);

    // 0x3216f0: 0x2403ff89  addiu       $v1, $zero, -0x77
    PS2X_PC(0x3216f0u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 4294967177));
    // 0x3216f4: 0xc  syscall     0
    PS2X_PC(0x3216f4u);
    PS2X_PC_SYNC(0x3216F8u);
runtime->handleSyscall(rdram, ctx, 0x0u);
label_3216f8:
    // 0x3216f8: 0x3e00008  jr          $ra
    PS2X_PC(0x3216F8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x3216F8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x321700u);
}
