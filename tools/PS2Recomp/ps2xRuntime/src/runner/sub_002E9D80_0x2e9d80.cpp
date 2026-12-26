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

// Function: sub_002E9D80
// Address: 0x2e9d80 - 0x2e9da0
void sub_002E9D80_0x2e9d80(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002E9D80_0x2e9d80");
#endif

    switch (ctx->pc) {
        case 0x2e9d90u: goto label_2e9d90;
        default: break;
    }

    PS2X_PC(0x2e9d80u);

    // 0x2e9d80: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2e9d80u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2e9d84: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2e9d84u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2e9d88: 0xc0bb73c  jal         func_2EDCF0
    PS2X_PC(0x2E9D88u);
    SET_GPR_U32(ctx, 31, 0x2E9D90u);
    PS2X_DELAY_BEGIN(0x2E9D8Cu, 0x2E9D88u);
    // 0x2e9d8c: 0x248402c0  addiu       $a0, $a0, 0x2C0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 704));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2EDCF0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2EDCF0u, 0x2E9D88u, 0x2E9D90u)) {
        return;
    }
    PS2X_PC(0x2E9D90u);
label_2e9d90:
    // 0x2e9d90: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2e9d90u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2e9d94: 0x3e00008  jr          $ra
    PS2X_PC(0x2E9D94u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2E9D98u, 0x2E9D94u);
        // 0x2e9d98: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2E9D94u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2E9D9Cu);
    // 0x2e9d9c: 0x0  nop
    PS2X_PC(0x2e9d9cu);
    // NOP
    PS2X_PC_SYNC(0x2e9da0u);
}
