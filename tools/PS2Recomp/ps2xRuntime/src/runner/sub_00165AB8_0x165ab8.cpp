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

// Function: sub_00165AB8
// Address: 0x165ab8 - 0x165af8
void sub_00165AB8_0x165ab8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00165AB8_0x165ab8");
#endif

    switch (ctx->pc) {
        case 0x165adcu: goto label_165adc;
        default: break;
    }

    PS2X_PC(0x165ab8u);

    // 0x165ab8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x165ab8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x165abc: 0x3108ffff  andi        $t0, $t0, 0xFFFF
    PS2X_PC(0x165abcu);
    SET_GPR_U64(ctx, 8, GPR_U64(ctx, 8) & (uint64_t)(uint16_t)65535);
    // 0x165ac0: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x165ac0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x165ac4: 0x10a00007  beqz        $a1, . + 4 + (0x7 << 2)
    PS2X_PC(0x165AC4u);
    {
        const bool branch_taken_0x165ac4 = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x165AC8u, 0x165AC4u);
        // 0x165ac8: 0xac806b1c  sw          $zero, 0x6B1C($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 27420), GPR_U32(ctx, 0));
        PS2X_DELAY_END();
        if (branch_taken_0x165ac4) {
            PS2X_PC_SYNC(0x165AE4u);
            goto label_165ae4;
        }
    }
    PS2X_PC(0x165ACCu);
    // 0x165acc: 0x120582d  daddu       $t3, $t1, $zero
    PS2X_PC(0x165accu);
    SET_GPR_U64(ctx, 11, (uint64_t)GPR_U64(ctx, 9) + (uint64_t)GPR_U64(ctx, 0));
    // 0x165ad0: 0x502d  daddu       $t2, $zero, $zero
    PS2X_PC(0x165ad0u);
    SET_GPR_U64(ctx, 10, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x165ad4: 0xc058ece  jal         func_163B38
    PS2X_PC(0x165AD4u);
    SET_GPR_U32(ctx, 31, 0x165ADCu);
    PS2X_DELAY_BEGIN(0x165AD8u, 0x165AD4u);
    // 0x165ad8: 0x482d  daddu       $t1, $zero, $zero (Delay Slot)
    SET_GPR_U64(ctx, 9, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x163B38u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x163B38u, 0x165AD4u, 0x165ADCu)) {
        return;
    }
    PS2X_PC(0x165ADCu);
label_165adc:
    // 0x165adc: 0x10000003  b           . + 4 + (0x3 << 2)
    PS2X_PC(0x165ADCu);
    {
        const bool branch_taken_0x165adc = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x165AE0u, 0x165ADCu);
        // 0x165ae0: 0xdfbf0000  ld          $ra, 0x0($sp) (Delay Slot)
        SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
        PS2X_DELAY_END();
        if (branch_taken_0x165adc) {
            PS2X_PC_SYNC(0x165AECu);
            goto label_165aec;
        }
    }
    PS2X_PC(0x165AE4u);
label_165ae4:
    // 0x165ae4: 0x24826afc  addiu       $v0, $a0, 0x6AFC
    PS2X_PC(0x165ae4u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 4), 27388));
    // 0x165ae8: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x165ae8u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
label_165aec:
    // 0x165aec: 0x3e00008  jr          $ra
    PS2X_PC(0x165AECu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x165AF0u, 0x165AECu);
        // 0x165af0: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x165AECu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x165AF4u);
    // 0x165af4: 0x0  nop
    PS2X_PC(0x165af4u);
    // NOP
    PS2X_PC_SYNC(0x165af8u);
}
