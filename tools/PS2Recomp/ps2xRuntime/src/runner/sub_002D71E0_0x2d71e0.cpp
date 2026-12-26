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

// Function: sub_002D71E0
// Address: 0x2d71e0 - 0x2d7200
void sub_002D71E0_0x2d71e0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002D71E0_0x2d71e0");
#endif

    switch (ctx->pc) {
        case 0x2d71f0u: goto label_2d71f0;
        default: break;
    }

    PS2X_PC(0x2d71e0u);

    // 0x2d71e0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2d71e0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2d71e4: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2d71e4u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2d71e8: 0xc0b5b00  jal         func_2D6C00
    PS2X_PC(0x2D71E8u);
    SET_GPR_U32(ctx, 31, 0x2D71F0u);
    PS2X_PC_SYNC(0x2D6C00u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2D6C00u, 0x2D71E8u, 0x2D71F0u)) {
        return;
    }
    PS2X_PC(0x2D71F0u);
label_2d71f0:
    // 0x2d71f0: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2d71f0u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2d71f4: 0x3e00008  jr          $ra
    PS2X_PC(0x2D71F4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2D71F8u, 0x2D71F4u);
        // 0x2d71f8: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2D71F4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2D71FCu);
    // 0x2d71fc: 0x0  nop
    PS2X_PC(0x2d71fcu);
    // NOP
    PS2X_PC_SYNC(0x2d7200u);
}
