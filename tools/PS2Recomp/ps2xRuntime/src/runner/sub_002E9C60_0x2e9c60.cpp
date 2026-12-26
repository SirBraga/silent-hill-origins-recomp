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

// Function: sub_002E9C60
// Address: 0x2e9c60 - 0x2e9c80
void sub_002E9C60_0x2e9c60(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002E9C60_0x2e9c60");
#endif

    switch (ctx->pc) {
        case 0x2e9c70u: goto label_2e9c70;
        default: break;
    }

    PS2X_PC(0x2e9c60u);

    // 0x2e9c60: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2e9c60u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2e9c64: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2e9c64u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2e9c68: 0xc0bb736  jal         func_2EDCD8
    PS2X_PC(0x2E9C68u);
    SET_GPR_U32(ctx, 31, 0x2E9C70u);
    PS2X_DELAY_BEGIN(0x2E9C6Cu, 0x2E9C68u);
    // 0x2e9c6c: 0x248402c0  addiu       $a0, $a0, 0x2C0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 704));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2EDCD8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2EDCD8u, 0x2E9C68u, 0x2E9C70u)) {
        return;
    }
    PS2X_PC(0x2E9C70u);
label_2e9c70:
    // 0x2e9c70: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2e9c70u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2e9c74: 0x3e00008  jr          $ra
    PS2X_PC(0x2E9C74u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2E9C78u, 0x2E9C74u);
        // 0x2e9c78: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2E9C74u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2E9C7Cu);
    // 0x2e9c7c: 0x0  nop
    PS2X_PC(0x2e9c7cu);
    // NOP
    PS2X_PC_SYNC(0x2e9c80u);
}
