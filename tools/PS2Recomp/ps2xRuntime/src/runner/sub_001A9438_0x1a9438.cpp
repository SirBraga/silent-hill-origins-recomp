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

// Function: sub_001A9438
// Address: 0x1a9438 - 0x1a9458
void sub_001A9438_0x1a9438(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001A9438_0x1a9438");
#endif

    switch (ctx->pc) {
        case 0x1a9448u: goto label_1a9448;
        default: break;
    }

    PS2X_PC(0x1a9438u);

    // 0x1a9438: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1a9438u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1a943c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1a943cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1a9440: 0xc06a548  jal         func_1A9520
    PS2X_PC(0x1A9440u);
    SET_GPR_U32(ctx, 31, 0x1A9448u);
    PS2X_PC_SYNC(0x1A9520u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1A9520u, 0x1A9440u, 0x1A9448u)) {
        return;
    }
    PS2X_PC(0x1A9448u);
label_1a9448:
    // 0x1a9448: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1a9448u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1a944c: 0x3e00008  jr          $ra
    PS2X_PC(0x1A944Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1A9450u, 0x1A944Cu);
        // 0x1a9450: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1A944Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1A9454u);
    // 0x1a9454: 0x0  nop
    PS2X_PC(0x1a9454u);
    // NOP
    PS2X_PC_SYNC(0x1a9458u);
}
