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

// Function: sub_0013B928
// Address: 0x13b928 - 0x13b950
void sub_0013B928_0x13b928(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0013B928_0x13b928");
#endif

    switch (ctx->pc) {
        case 0x13b944u: goto label_13b944;
        default: break;
    }

    PS2X_PC(0x13b928u);

    // 0x13b928: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x13b928u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x13b92c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x13b92cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x13b930: 0x8c85000c  lw          $a1, 0xC($a0)
    PS2X_PC(0x13b930u);
    SET_GPR_S32(ctx, 5, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 12)));
    // 0x13b934: 0x10a00004  beqz        $a1, . + 4 + (0x4 << 2)
    PS2X_PC(0x13B934u);
    {
        const bool branch_taken_0x13b934 = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x13B938u, 0x13B934u);
        // 0x13b938: 0xdfbf0000  ld          $ra, 0x0($sp) (Delay Slot)
        SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
        PS2X_DELAY_END();
        if (branch_taken_0x13b934) {
            PS2X_PC_SYNC(0x13B948u);
            goto label_13b948;
        }
    }
    PS2X_PC(0x13B93Cu);
    // 0x13b93c: 0xc04ee54  jal         func_13B950
    PS2X_PC(0x13B93Cu);
    SET_GPR_U32(ctx, 31, 0x13B944u);
    PS2X_PC_SYNC(0x13B950u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x13B950u, 0x13B93Cu, 0x13B944u)) {
        return;
    }
    PS2X_PC(0x13B944u);
label_13b944:
    // 0x13b944: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x13b944u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
label_13b948:
    // 0x13b948: 0x3e00008  jr          $ra
    PS2X_PC(0x13B948u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x13B94Cu, 0x13B948u);
        // 0x13b94c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x13B948u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x13B950u);
}
