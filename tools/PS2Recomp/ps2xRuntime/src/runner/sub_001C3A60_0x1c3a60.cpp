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

// Function: sub_001C3A60
// Address: 0x1c3a60 - 0x1c3a80
void sub_001C3A60_0x1c3a60(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001C3A60_0x1c3a60");
#endif

    switch (ctx->pc) {
        case 0x1c3a74u: goto label_1c3a74;
        default: break;
    }

    PS2X_PC(0x1c3a60u);

    // 0x1c3a60: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1c3a60u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1c3a64: 0x80102d  daddu       $v0, $a0, $zero
    PS2X_PC(0x1c3a64u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1c3a68: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1c3a68u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1c3a6c: 0xc06bce2  jal         func_1AF388
    PS2X_PC(0x1C3A6Cu);
    SET_GPR_U32(ctx, 31, 0x1C3A74u);
    PS2X_DELAY_BEGIN(0x1C3A70u, 0x1C3A6Cu);
    // 0x1c3a70: 0xac400260  sw          $zero, 0x260($v0) (Delay Slot)
    WRITE32(ADD32(GPR_U32(ctx, 2), 608), GPR_U32(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1AF388u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1AF388u, 0x1C3A6Cu, 0x1C3A74u)) {
        return;
    }
    PS2X_PC(0x1C3A74u);
label_1c3a74:
    // 0x1c3a74: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1c3a74u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1c3a78: 0x3e00008  jr          $ra
    PS2X_PC(0x1C3A78u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1C3A7Cu, 0x1C3A78u);
        // 0x1c3a7c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1C3A78u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1C3A80u);
}
