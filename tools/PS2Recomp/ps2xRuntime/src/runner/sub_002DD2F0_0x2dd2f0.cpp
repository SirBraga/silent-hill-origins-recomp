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

// Function: sub_002DD2F0
// Address: 0x2dd2f0 - 0x2dd300
void sub_002DD2F0_0x2dd2f0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002DD2F0_0x2dd2f0");
#endif

    PS2X_PC(0x2dd2f0u);

    // 0x2dd2f0: 0x3e00008  jr          $ra
    PS2X_PC(0x2DD2F0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2DD2F4u, 0x2DD2F0u);
        // 0x2dd2f4: 0x8f828be4  lw          $v0, -0x741C($gp) (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 28), 4294937572)));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2DD2F0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2DD2F8u);
    // 0x2dd2f8: 0x27bd0070  addiu       $sp, $sp, 0x70
    PS2X_PC(0x2dd2f8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 112));
    // 0x2dd2fc: 0x0  nop
    PS2X_PC(0x2dd2fcu);
    // NOP
    PS2X_PC_SYNC(0x2dd300u);
}
