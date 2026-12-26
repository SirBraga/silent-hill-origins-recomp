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

// Function: sub_002D62D0
// Address: 0x2d62d0 - 0x2d62f0
void sub_002D62D0_0x2d62d0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002D62D0_0x2d62d0");
#endif

    switch (ctx->pc) {
        case 0x2d62e0u: goto label_2d62e0;
        default: break;
    }

    PS2X_PC(0x2d62d0u);

    // 0x2d62d0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2d62d0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2d62d4: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2d62d4u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2d62d8: 0xc0aa890  jal         func_2AA240
    PS2X_PC(0x2D62D8u);
    SET_GPR_U32(ctx, 31, 0x2D62E0u);
    PS2X_PC_SYNC(0x2AA240u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2AA240u, 0x2D62D8u, 0x2D62E0u)) {
        return;
    }
    PS2X_PC(0x2D62E0u);
label_2d62e0:
    // 0x2d62e0: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2d62e0u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2d62e4: 0x3e00008  jr          $ra
    PS2X_PC(0x2D62E4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2D62E8u, 0x2D62E4u);
        // 0x2d62e8: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2D62E4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2D62ECu);
    // 0x2d62ec: 0x0  nop
    PS2X_PC(0x2d62ecu);
    // NOP
    PS2X_PC_SYNC(0x2d62f0u);
}
