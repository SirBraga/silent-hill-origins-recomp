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

// Function: sub_00146CF0
// Address: 0x146cf0 - 0x146d10
void sub_00146CF0_0x146cf0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00146CF0_0x146cf0");
#endif

    switch (ctx->pc) {
        case 0x146d04u: goto label_146d04;
        default: break;
    }

    PS2X_PC(0x146cf0u);

    // 0x146cf0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x146cf0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x146cf4: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x146cf4u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x146cf8: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x146cf8u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x146cfc: 0xc05199e  jal         func_146678
    PS2X_PC(0x146CFCu);
    SET_GPR_U32(ctx, 31, 0x146D04u);
    PS2X_DELAY_BEGIN(0x146D00u, 0x146CFCu);
    // 0x146d00: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x146678u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x146678u, 0x146CFCu, 0x146D04u)) {
        return;
    }
    PS2X_PC(0x146D04u);
label_146d04:
    // 0x146d04: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x146d04u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x146d08: 0x3e00008  jr          $ra
    PS2X_PC(0x146D08u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x146D0Cu, 0x146D08u);
        // 0x146d0c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x146D08u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x146D10u);
}
