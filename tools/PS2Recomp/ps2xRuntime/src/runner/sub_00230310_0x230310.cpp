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

// Function: sub_00230310
// Address: 0x230310 - 0x230338
void sub_00230310_0x230310(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00230310_0x230310");
#endif

    switch (ctx->pc) {
        case 0x230318u: goto label_230318;
        default: break;
    }

    PS2X_PC(0x230310u);

    // 0x230310: 0x10800007  beqz        $a0, . + 4 + (0x7 << 2)
    PS2X_PC(0x230310u);
    {
        const bool branch_taken_0x230310 = (GPR_U64(ctx, 4) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x230314u, 0x230310u);
        // 0x230314: 0x2402ffff  addiu       $v0, $zero, -0x1 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 4294967295));
        PS2X_DELAY_END();
        if (branch_taken_0x230310) {
            PS2X_PC_SYNC(0x230330u);
            goto label_230330;
        }
    }
    PS2X_PC(0x230318u);
label_230318:
    // 0x230318: 0x42042  srl         $a0, $a0, 1
    PS2X_PC(0x230318u);
    SET_GPR_S32(ctx, 4, (int32_t)SRL32(GPR_U32(ctx, 4), 1));
    // 0x23031c: 0x0  nop
    PS2X_PC(0x23031cu);
    // NOP
    // 0x230320: 0x0  nop
    PS2X_PC(0x230320u);
    // NOP
    // 0x230324: 0x0  nop
    PS2X_PC(0x230324u);
    // NOP
    // 0x230328: 0x1480fffb  bnez        $a0, . + 4 + (-0x5 << 2)
    PS2X_PC(0x230328u);
    {
        const bool branch_taken_0x230328 = (GPR_U64(ctx, 4) != GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x23032Cu, 0x230328u);
        // 0x23032c: 0x24420001  addiu       $v0, $v0, 0x1 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 1));
        PS2X_DELAY_END();
        if (branch_taken_0x230328) {
            PS2X_PC_SYNC(0x230318u);
            if (PS2X_EE_CHECKPOINT()) {
                return;
            }
            goto label_230318;
        }
    }
    PS2X_PC(0x230330u);
label_230330:
    // 0x230330: 0x3e00008  jr          $ra
    PS2X_PC(0x230330u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x230330u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x230338u);
}
