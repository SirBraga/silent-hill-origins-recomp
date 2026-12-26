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

// Function: sub_002ECC70
// Address: 0x2ecc70 - 0x2eccb0
void sub_002ECC70_0x2ecc70(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002ECC70_0x2ecc70");
#endif

    switch (ctx->pc) {
        case 0x2ecc88u: goto label_2ecc88;
        case 0x2ecca4u: goto label_2ecca4;
        default: break;
    }

    PS2X_PC(0x2ecc70u);

    // 0x2ecc70: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2ecc70u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2ecc74: 0x8f828cb4  lw          $v0, -0x734C($gp)
    PS2X_PC(0x2ecc74u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 28), 4294937780)));
    // 0x2ecc78: 0x10400007  beqz        $v0, . + 4 + (0x7 << 2)
    PS2X_PC(0x2ECC78u);
    {
        const bool branch_taken_0x2ecc78 = (GPR_U64(ctx, 2) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x2ECC7Cu, 0x2ECC78u);
        // 0x2ecc7c: 0xffbf0000  sd          $ra, 0x0($sp) (Delay Slot)
        WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
        PS2X_DELAY_END();
        if (branch_taken_0x2ecc78) {
            PS2X_PC_SYNC(0x2ECC98u);
            goto label_2ecc98;
        }
    }
    PS2X_PC(0x2ECC80u);
    // 0x2ecc80: 0xc0bb4ca  jal         func_2ED328
    PS2X_PC(0x2ECC80u);
    SET_GPR_U32(ctx, 31, 0x2ECC88u);
    PS2X_PC_SYNC(0x2ED328u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2ED328u, 0x2ECC80u, 0x2ECC88u)) {
        return;
    }
    PS2X_PC(0x2ECC88u);
label_2ecc88:
    // 0x2ecc88: 0x54400003  bnel        $v0, $zero, . + 4 + (0x3 << 2)
    PS2X_PC(0x2ECC88u);
    {
        const bool branch_taken_0x2ecc88 = (GPR_U64(ctx, 2) != GPR_U64(ctx, 0));
        if (branch_taken_0x2ecc88) {
            PS2X_DELAY_BEGIN(0x2ECC8Cu, 0x2ECC88u);
            // 0x2ecc8c: 0xaf808cb4  sw          $zero, -0x734C($gp) (Delay Slot)
            WRITE32(ADD32(GPR_U32(ctx, 28), 4294937780), GPR_U32(ctx, 0));
            PS2X_DELAY_END();
            PS2X_PC_SYNC(0x2ECC98u);
            goto label_2ecc98;
        }
    }
    PS2X_PC(0x2ECC90u);
    // 0x2ecc90: 0x10000004  b           . + 4 + (0x4 << 2)
    PS2X_PC(0x2ECC90u);
    {
        const bool branch_taken_0x2ecc90 = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x2ECC94u, 0x2ECC90u);
        // 0x2ecc94: 0x102d  daddu       $v0, $zero, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        if (branch_taken_0x2ecc90) {
            PS2X_PC_SYNC(0x2ECCA4u);
            goto label_2ecca4;
        }
    }
    PS2X_PC(0x2ECC98u);
label_2ecc98:
    // 0x2ecc98: 0x3c040071  lui         $a0, 0x71
    PS2X_PC(0x2ecc98u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)113 << 16));
    // 0x2ecc9c: 0xc0b8df0  jal         func_2E37C0
    PS2X_PC(0x2ECC9Cu);
    SET_GPR_U32(ctx, 31, 0x2ECCA4u);
    PS2X_DELAY_BEGIN(0x2ECCA0u, 0x2ECC9Cu);
    // 0x2ecca0: 0x2484e7a0  addiu       $a0, $a0, -0x1860 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 4294961056));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2E37C0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2E37C0u, 0x2ECC9Cu, 0x2ECCA4u)) {
        return;
    }
    PS2X_PC(0x2ECCA4u);
label_2ecca4:
    // 0x2ecca4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2ecca4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2ecca8: 0x3e00008  jr          $ra
    PS2X_PC(0x2ECCA8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2ECCACu, 0x2ECCA8u);
        // 0x2eccac: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2ECCA8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x2ECCB0u);
}
