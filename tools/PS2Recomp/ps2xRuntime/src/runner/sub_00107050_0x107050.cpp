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

// Function: sub_00107050
// Address: 0x107050 - 0x107070
void sub_00107050_0x107050(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00107050_0x107050");
#endif

    switch (ctx->pc) {
        case 0x107064u: goto label_107064;
        default: break;
    }

    PS2X_PC(0x107050u);

    // 0x107050: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x107050u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x107054: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x107054u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x107058: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x107058u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x10705c: 0xc041b14  jal         func_106C50
    PS2X_PC(0x10705Cu);
    SET_GPR_U32(ctx, 31, 0x107064u);
    PS2X_DELAY_BEGIN(0x107060u, 0x10705Cu);
    // 0x107060: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x106C50u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x106C50u, 0x10705Cu, 0x107064u)) {
        return;
    }
    PS2X_PC(0x107064u);
label_107064:
    // 0x107064: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x107064u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x107068: 0x3e00008  jr          $ra
    PS2X_PC(0x107068u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x10706Cu, 0x107068u);
        // 0x10706c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x107068u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x107070u);
}
