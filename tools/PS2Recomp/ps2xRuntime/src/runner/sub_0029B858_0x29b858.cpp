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

// Function: sub_0029B858
// Address: 0x29b858 - 0x29b878
void sub_0029B858_0x29b858(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0029B858_0x29b858");
#endif

    switch (ctx->pc) {
        case 0x29b868u: goto label_29b868;
        default: break;
    }

    PS2X_PC(0x29b858u);

    // 0x29b858: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x29b858u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x29b85c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x29b85cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x29b860: 0xc0a7a02  jal         func_29E808
    PS2X_PC(0x29B860u);
    SET_GPR_U32(ctx, 31, 0x29B868u);
    PS2X_PC_SYNC(0x29E808u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x29E808u, 0x29B860u, 0x29B868u)) {
        return;
    }
    PS2X_PC(0x29B868u);
label_29b868:
    // 0x29b868: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x29b868u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x29b86c: 0x3e00008  jr          $ra
    PS2X_PC(0x29B86Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x29B870u, 0x29B86Cu);
        // 0x29b870: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x29B86Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x29B874u);
    // 0x29b874: 0x0  nop
    PS2X_PC(0x29b874u);
    // NOP
    PS2X_PC_SYNC(0x29b878u);
}
