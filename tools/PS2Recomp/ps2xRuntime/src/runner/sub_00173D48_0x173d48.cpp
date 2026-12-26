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

// Function: sub_00173D48
// Address: 0x173d48 - 0x173d68
void sub_00173D48_0x173d48(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00173D48_0x173d48");
#endif

    switch (ctx->pc) {
        case 0x173d5cu: goto label_173d5c;
        default: break;
    }

    PS2X_PC(0x173d48u);

    // 0x173d48: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x173d48u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x173d4c: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x173d4cu);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x173d50: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x173d50u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x173d54: 0xc05cea4  jal         func_173A90
    PS2X_PC(0x173D54u);
    SET_GPR_U32(ctx, 31, 0x173D5Cu);
    PS2X_DELAY_BEGIN(0x173D58u, 0x173D54u);
    // 0x173d58: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x173A90u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x173A90u, 0x173D54u, 0x173D5Cu)) {
        return;
    }
    PS2X_PC(0x173D5Cu);
label_173d5c:
    // 0x173d5c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x173d5cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x173d60: 0x3e00008  jr          $ra
    PS2X_PC(0x173D60u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x173D64u, 0x173D60u);
        // 0x173d64: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x173D60u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x173D68u);
}
