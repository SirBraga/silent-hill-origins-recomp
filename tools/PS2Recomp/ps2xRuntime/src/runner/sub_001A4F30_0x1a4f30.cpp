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

// Function: sub_001A4F30
// Address: 0x1a4f30 - 0x1a4f50
void sub_001A4F30_0x1a4f30(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001A4F30_0x1a4f30");
#endif

    switch (ctx->pc) {
        case 0x1a4f44u: goto label_1a4f44;
        default: break;
    }

    PS2X_PC(0x1a4f30u);

    // 0x1a4f30: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1a4f30u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1a4f34: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x1a4f34u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1a4f38: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1a4f38u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1a4f3c: 0xc0691ac  jal         func_1A46B0
    PS2X_PC(0x1A4F3Cu);
    SET_GPR_U32(ctx, 31, 0x1A4F44u);
    PS2X_DELAY_BEGIN(0x1A4F40u, 0x1A4F3Cu);
    // 0x1a4f40: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1A46B0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1A46B0u, 0x1A4F3Cu, 0x1A4F44u)) {
        return;
    }
    PS2X_PC(0x1A4F44u);
label_1a4f44:
    // 0x1a4f44: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1a4f44u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1a4f48: 0x3e00008  jr          $ra
    PS2X_PC(0x1A4F48u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1A4F4Cu, 0x1A4F48u);
        // 0x1a4f4c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1A4F48u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1A4F50u);
}
