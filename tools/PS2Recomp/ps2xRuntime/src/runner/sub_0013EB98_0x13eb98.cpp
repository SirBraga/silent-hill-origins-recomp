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

// Function: sub_0013EB98
// Address: 0x13eb98 - 0x13ebd0
void sub_0013EB98_0x13eb98(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0013EB98_0x13eb98");
#endif

    switch (ctx->pc) {
        case 0x13ebc4u: goto label_13ebc4;
        default: break;
    }

    PS2X_PC(0x13eb98u);

    // 0x13eb98: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x13eb98u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x13eb9c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x13eb9cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x13eba0: 0x8c8200dc  lw          $v0, 0xDC($a0)
    PS2X_PC(0x13eba0u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 220)));
    // 0x13eba4: 0x8c8300d8  lw          $v1, 0xD8($a0)
    PS2X_PC(0x13eba4u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 216)));
    // 0x13eba8: 0x24420001  addiu       $v0, $v0, 0x1
    PS2X_PC(0x13eba8u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 1));
    // 0x13ebac: 0x14430005  bne         $v0, $v1, . + 4 + (0x5 << 2)
    PS2X_PC(0x13EBACu);
    {
        const bool branch_taken_0x13ebac = (GPR_U64(ctx, 2) != GPR_U64(ctx, 3));
        PS2X_DELAY_BEGIN(0x13EBB0u, 0x13EBACu);
        // 0x13ebb0: 0xac8200dc  sw          $v0, 0xDC($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 220), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        if (branch_taken_0x13ebac) {
            PS2X_PC_SYNC(0x13EBC4u);
            goto label_13ebc4;
        }
    }
    PS2X_PC(0x13EBB4u);
    // 0x13ebb4: 0x2484004c  addiu       $a0, $a0, 0x4C
    PS2X_PC(0x13ebb4u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 76));
    // 0x13ebb8: 0x24020001  addiu       $v0, $zero, 0x1
    PS2X_PC(0x13ebb8u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x13ebbc: 0xc041f10  jal         func_107C40
    PS2X_PC(0x13EBBCu);
    SET_GPR_U32(ctx, 31, 0x13EBC4u);
    PS2X_DELAY_BEGIN(0x13EBC0u, 0x13EBBCu);
    // 0x13ebc0: 0xac820034  sw          $v0, 0x34($a0) (Delay Slot)
    WRITE32(ADD32(GPR_U32(ctx, 4), 52), GPR_U32(ctx, 2));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x107C40u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x107C40u, 0x13EBBCu, 0x13EBC4u)) {
        return;
    }
    PS2X_PC(0x13EBC4u);
label_13ebc4:
    // 0x13ebc4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x13ebc4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x13ebc8: 0x3e00008  jr          $ra
    PS2X_PC(0x13EBC8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x13EBCCu, 0x13EBC8u);
        // 0x13ebcc: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x13EBC8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x13EBD0u);
}
