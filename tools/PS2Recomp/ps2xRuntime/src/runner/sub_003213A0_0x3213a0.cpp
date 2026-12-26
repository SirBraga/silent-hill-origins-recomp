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

// Function: sub_003213A0
// Address: 0x3213a0 - 0x3213c0
void sub_003213A0_0x3213a0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_003213A0_0x3213a0");
#endif

    switch (ctx->pc) {
        case 0x3213a8u: goto label_3213a8;
        case 0x3213b8u: goto label_3213b8;
        default: break;
    }

    PS2X_PC(0x3213a0u);

    // 0x3213a0: 0x2403ffb8  addiu       $v1, $zero, -0x48
    PS2X_PC(0x3213a0u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 4294967224));
    // 0x3213a4: 0xc  syscall     0
    PS2X_PC(0x3213a4u);
    PS2X_PC_SYNC(0x3213A8u);
runtime->handleSyscall(rdram, ctx, 0x0u);
label_3213a8:
    // 0x3213a8: 0x3e00008  jr          $ra
    PS2X_PC(0x3213A8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x3213A8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x3213B0u);
    // 0x3213b0: 0x24030049  addiu       $v1, $zero, 0x49
    PS2X_PC(0x3213b0u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 73));
    // 0x3213b4: 0xc  syscall     0
    PS2X_PC(0x3213b4u);
    PS2X_PC_SYNC(0x3213B8u);
runtime->handleSyscall(rdram, ctx, 0x0u);
label_3213b8:
    // 0x3213b8: 0x3e00008  jr          $ra
    PS2X_PC(0x3213B8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x3213B8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x3213C0u);
}
