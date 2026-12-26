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

// Function: sub_002DC7F8
// Address: 0x2dc7f8 - 0x2dc828
void sub_002DC7F8_0x2dc7f8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002DC7F8_0x2dc7f8");
#endif

    switch (ctx->pc) {
        case 0x2dc81cu: goto label_2dc81c;
        default: break;
    }

    PS2X_PC(0x2dc7f8u);

    // 0x2dc7f8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2dc7f8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2dc7fc: 0x3c02002e  lui         $v0, 0x2E
    PS2X_PC(0x2dc7fcu);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)46 << 16));
    // 0x2dc800: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2dc800u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2dc804: 0x2442c770  addiu       $v0, $v0, -0x3890
    PS2X_PC(0x2dc804u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 4294952816));
    // 0x2dc808: 0x8c830004  lw          $v1, 0x4($a0)
    PS2X_PC(0x2dc808u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 4)));
    // 0x2dc80c: 0x14620004  bne         $v1, $v0, . + 4 + (0x4 << 2)
    PS2X_PC(0x2DC80Cu);
    {
        const bool branch_taken_0x2dc80c = (GPR_U64(ctx, 3) != GPR_U64(ctx, 2));
        PS2X_DELAY_BEGIN(0x2DC810u, 0x2DC80Cu);
        // 0x2dc810: 0xdfbf0000  ld          $ra, 0x0($sp) (Delay Slot)
        SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
        PS2X_DELAY_END();
        if (branch_taken_0x2dc80c) {
            PS2X_PC_SYNC(0x2DC820u);
            goto label_2dc820;
        }
    }
    PS2X_PC(0x2DC814u);
    // 0x2dc814: 0xc0b7056  jal         func_2DC158
    PS2X_PC(0x2DC814u);
    SET_GPR_U32(ctx, 31, 0x2DC81Cu);
    PS2X_PC_SYNC(0x2DC158u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2DC158u, 0x2DC814u, 0x2DC81Cu)) {
        return;
    }
    PS2X_PC(0x2DC81Cu);
label_2dc81c:
    // 0x2dc81c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2dc81cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
label_2dc820:
    // 0x2dc820: 0x3e00008  jr          $ra
    PS2X_PC(0x2DC820u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2DC824u, 0x2DC820u);
        // 0x2dc824: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2DC820u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x2DC828u);
}
