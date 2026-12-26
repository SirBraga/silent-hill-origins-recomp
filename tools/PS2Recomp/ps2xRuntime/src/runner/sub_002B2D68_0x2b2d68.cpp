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

// Function: sub_002B2D68
// Address: 0x2b2d68 - 0x2b2d88
void sub_002B2D68_0x2b2d68(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002B2D68_0x2b2d68");
#endif

    switch (ctx->pc) {
        case 0x2b2d78u: goto label_2b2d78;
        default: break;
    }

    PS2X_PC(0x2b2d68u);

    // 0x2b2d68: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2b2d68u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2b2d6c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2b2d6cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2b2d70: 0xc0aa70e  jal         func_2A9C38
    PS2X_PC(0x2B2D70u);
    SET_GPR_U32(ctx, 31, 0x2B2D78u);
    PS2X_DELAY_BEGIN(0x2B2D74u, 0x2B2D70u);
    // 0x2b2d74: 0x8c840000  lw          $a0, 0x0($a0) (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 0)));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2A9C38u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2A9C38u, 0x2B2D70u, 0x2B2D78u)) {
        return;
    }
    PS2X_PC(0x2B2D78u);
label_2b2d78:
    // 0x2b2d78: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2b2d78u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2b2d7c: 0x3e00008  jr          $ra
    PS2X_PC(0x2B2D7Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2B2D80u, 0x2B2D7Cu);
        // 0x2b2d80: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2B2D7Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2B2D84u);
    // 0x2b2d84: 0x0  nop
    PS2X_PC(0x2b2d84u);
    // NOP
    PS2X_PC_SYNC(0x2b2d88u);
}
