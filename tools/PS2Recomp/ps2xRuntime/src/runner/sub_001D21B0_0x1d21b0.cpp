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

// Function: sub_001D21B0
// Address: 0x1d21b0 - 0x1d21d0
void sub_001D21B0_0x1d21b0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001D21B0_0x1d21b0");
#endif

    switch (ctx->pc) {
        case 0x1d21c0u: goto label_1d21c0;
        default: break;
    }

    PS2X_PC(0x1d21b0u);

    // 0x1d21b0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1d21b0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1d21b4: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1d21b4u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1d21b8: 0xc07459a  jal         func_1D1668
    PS2X_PC(0x1D21B8u);
    SET_GPR_U32(ctx, 31, 0x1D21C0u);
    PS2X_DELAY_BEGIN(0x1D21BCu, 0x1D21B8u);
    // 0x1d21bc: 0x24040002  addiu       $a0, $zero, 0x2 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1D1668u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1D1668u, 0x1D21B8u, 0x1D21C0u)) {
        return;
    }
    PS2X_PC(0x1D21C0u);
label_1d21c0:
    // 0x1d21c0: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1d21c0u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1d21c4: 0x3e00008  jr          $ra
    PS2X_PC(0x1D21C4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1D21C8u, 0x1D21C4u);
        // 0x1d21c8: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1D21C4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1D21CCu);
    // 0x1d21cc: 0x0  nop
    PS2X_PC(0x1d21ccu);
    // NOP
    PS2X_PC_SYNC(0x1d21d0u);
}
