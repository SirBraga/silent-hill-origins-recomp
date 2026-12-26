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

// Function: sub_00276900
// Address: 0x276900 - 0x276930
void sub_00276900_0x276900(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00276900_0x276900");
#endif

    switch (ctx->pc) {
        case 0x276920u: goto label_276920;
        default: break;
    }

    PS2X_PC(0x276900u);

    // 0x276900: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x276900u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x276904: 0x852021  addu        $a0, $a0, $a1
    PS2X_PC(0x276904u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), GPR_U32(ctx, 5)));
    // 0x276908: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x276908u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x27690c: 0x8c840000  lw          $a0, 0x0($a0)
    PS2X_PC(0x27690cu);
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 0)));
    // 0x276910: 0x50800004  beql        $a0, $zero, . + 4 + (0x4 << 2)
    PS2X_PC(0x276910u);
    {
        const bool branch_taken_0x276910 = (GPR_U64(ctx, 4) == GPR_U64(ctx, 0));
        if (branch_taken_0x276910) {
            PS2X_DELAY_BEGIN(0x276914u, 0x276910u);
            // 0x276914: 0x102d  daddu       $v0, $zero, $zero (Delay Slot)
            SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
            PS2X_DELAY_END();
            PS2X_PC_SYNC(0x276924u);
            goto label_276924;
        }
    }
    PS2X_PC(0x276918u);
    // 0x276918: 0xc09f5b6  jal         func_27D6D8
    PS2X_PC(0x276918u);
    SET_GPR_U32(ctx, 31, 0x276920u);
    PS2X_PC_SYNC(0x27D6D8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x27D6D8u, 0x276918u, 0x276920u)) {
        return;
    }
    PS2X_PC(0x276920u);
label_276920:
    // 0x276920: 0x24420010  addiu       $v0, $v0, 0x10
    PS2X_PC(0x276920u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 16));
label_276924:
    // 0x276924: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x276924u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x276928: 0x3e00008  jr          $ra
    PS2X_PC(0x276928u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x27692Cu, 0x276928u);
        // 0x27692c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x276928u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x276930u);
}
