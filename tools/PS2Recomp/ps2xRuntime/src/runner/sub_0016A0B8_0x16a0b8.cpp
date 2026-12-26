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

// Function: sub_0016A0B8
// Address: 0x16a0b8 - 0x16a0d8
void sub_0016A0B8_0x16a0b8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0016A0B8_0x16a0b8");
#endif

    switch (ctx->pc) {
        case 0x16a0ccu: goto label_16a0cc;
        default: break;
    }

    PS2X_PC(0x16a0b8u);

    // 0x16a0b8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x16a0b8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x16a0bc: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x16a0bcu);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x16a0c0: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x16a0c0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x16a0c4: 0xc05a72c  jal         func_169CB0
    PS2X_PC(0x16A0C4u);
    SET_GPR_U32(ctx, 31, 0x16A0CCu);
    PS2X_DELAY_BEGIN(0x16A0C8u, 0x16A0C4u);
    // 0x16a0c8: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x169CB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x169CB0u, 0x16A0C4u, 0x16A0CCu)) {
        return;
    }
    PS2X_PC(0x16A0CCu);
label_16a0cc:
    // 0x16a0cc: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x16a0ccu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x16a0d0: 0x3e00008  jr          $ra
    PS2X_PC(0x16A0D0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x16A0D4u, 0x16A0D0u);
        // 0x16a0d4: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x16A0D0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x16A0D8u);
}
