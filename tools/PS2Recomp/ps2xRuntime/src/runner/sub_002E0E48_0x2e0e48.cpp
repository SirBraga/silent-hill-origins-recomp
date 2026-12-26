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

// Function: sub_002E0E48
// Address: 0x2e0e48 - 0x2e0e98
void sub_002E0E48_0x2e0e48(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002E0E48_0x2e0e48");
#endif

    switch (ctx->pc) {
        case 0x2e0e74u: goto label_2e0e74;
        default: break;
    }

    PS2X_PC(0x2e0e48u);

    // 0x2e0e48: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2e0e48u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2e0e4c: 0x3c080071  lui         $t0, 0x71
    PS2X_PC(0x2e0e4cu);
    SET_GPR_S32(ctx, 8, (int32_t)((uint32_t)113 << 16));
    // 0x2e0e50: 0x3c090004  lui         $t1, 0x4
    PS2X_PC(0x2e0e50u);
    SET_GPR_S32(ctx, 9, (int32_t)((uint32_t)4 << 16));
    // 0x2e0e54: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2e0e54u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2e0e58: 0x250880e0  addiu       $t0, $t0, -0x7F20
    PS2X_PC(0x2e0e58u);
    SET_GPR_S32(ctx, 8, (int32_t)ADD32(GPR_U32(ctx, 8), 4294934752));
    // 0x2e0e5c: 0x2404000c  addiu       $a0, $zero, 0xC
    PS2X_PC(0x2e0e5cu);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 12));
    // 0x2e0e60: 0x24050020  addiu       $a1, $zero, 0x20
    PS2X_PC(0x2e0e60u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 32));
    // 0x2e0e64: 0x302d  daddu       $a2, $zero, $zero
    PS2X_PC(0x2e0e64u);
    SET_GPR_U64(ctx, 6, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x2e0e68: 0x382d  daddu       $a3, $zero, $zero
    PS2X_PC(0x2e0e68u);
    SET_GPR_U64(ctx, 7, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x2e0e6c: 0xc0b8270  jal         func_2E09C0
    PS2X_PC(0x2E0E6Cu);
    SET_GPR_U32(ctx, 31, 0x2E0E74u);
    PS2X_DELAY_BEGIN(0x2E0E70u, 0x2E0E6Cu);
    // 0x2e0e70: 0x35290804  ori         $t1, $t1, 0x804 (Delay Slot)
    SET_GPR_U64(ctx, 9, GPR_U64(ctx, 9) | (uint64_t)(uint16_t)2052);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2E09C0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2E09C0u, 0x2E0E6Cu, 0x2E0E74u)) {
        return;
    }
    PS2X_PC(0x2E0E74u);
label_2e0e74:
    // 0x2e0e74: 0x14400003  bnez        $v0, . + 4 + (0x3 << 2)
    PS2X_PC(0x2E0E74u);
    {
        const bool branch_taken_0x2e0e74 = (GPR_U64(ctx, 2) != GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x2E0E78u, 0x2E0E74u);
        // 0x2e0e78: 0x24030001  addiu       $v1, $zero, 0x1 (Delay Slot)
        SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
        PS2X_DELAY_END();
        if (branch_taken_0x2e0e74) {
            PS2X_PC_SYNC(0x2E0E84u);
            goto label_2e0e84;
        }
    }
    PS2X_PC(0x2E0E7Cu);
    // 0x2e0e7c: 0x10000003  b           . + 4 + (0x3 << 2)
    PS2X_PC(0x2E0E7Cu);
    {
        const bool branch_taken_0x2e0e7c = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x2E0E80u, 0x2E0E7Cu);
        // 0x2e0e80: 0x102d  daddu       $v0, $zero, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        if (branch_taken_0x2e0e7c) {
            PS2X_PC_SYNC(0x2E0E8Cu);
            goto label_2e0e8c;
        }
    }
    PS2X_PC(0x2E0E84u);
label_2e0e84:
    // 0x2e0e84: 0x24020001  addiu       $v0, $zero, 0x1
    PS2X_PC(0x2e0e84u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x2e0e88: 0xaf838c34  sw          $v1, -0x73CC($gp)
    PS2X_PC(0x2e0e88u);
    WRITE32(ADD32(GPR_U32(ctx, 28), 4294937652), GPR_U32(ctx, 3));
label_2e0e8c:
    // 0x2e0e8c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2e0e8cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2e0e90: 0x3e00008  jr          $ra
    PS2X_PC(0x2E0E90u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2E0E94u, 0x2E0E90u);
        // 0x2e0e94: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2E0E90u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x2E0E98u);
}
