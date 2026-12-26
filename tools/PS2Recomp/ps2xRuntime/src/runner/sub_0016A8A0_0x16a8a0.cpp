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

// Function: sub_0016A8A0
// Address: 0x16a8a0 - 0x16a8c0
void sub_0016A8A0_0x16a8a0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0016A8A0_0x16a8a0");
#endif

    switch (ctx->pc) {
        case 0x16a8b4u: goto label_16a8b4;
        default: break;
    }

    PS2X_PC(0x16a8a0u);

    // 0x16a8a0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x16a8a0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x16a8a4: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x16a8a4u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x16a8a8: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x16a8a8u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x16a8ac: 0xc05a968  jal         func_16A5A0
    PS2X_PC(0x16A8ACu);
    SET_GPR_U32(ctx, 31, 0x16A8B4u);
    PS2X_DELAY_BEGIN(0x16A8B0u, 0x16A8ACu);
    // 0x16a8b0: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x16A5A0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x16A5A0u, 0x16A8ACu, 0x16A8B4u)) {
        return;
    }
    PS2X_PC(0x16A8B4u);
label_16a8b4:
    // 0x16a8b4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x16a8b4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x16a8b8: 0x3e00008  jr          $ra
    PS2X_PC(0x16A8B8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x16A8BCu, 0x16A8B8u);
        // 0x16a8bc: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x16A8B8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x16A8C0u);
}
