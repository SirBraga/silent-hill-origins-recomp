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

// Function: sub_001DD788
// Address: 0x1dd788 - 0x1dd7a0
void sub_001DD788_0x1dd788(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001DD788_0x1dd788");
#endif

    PS2X_PC(0x1dd788u);

    // 0x1dd788: 0x3e00008  jr          $ra
    PS2X_PC(0x1DD788u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1DD78Cu, 0x1DD788u);
        // 0x1dd78c: 0x24020008  addiu       $v0, $zero, 0x8 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 8));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1DD788u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1DD790u);
    // 0x1dd790: 0x0  nop
    PS2X_PC(0x1dd790u);
    // NOP
    // 0x1dd794: 0x0  nop
    PS2X_PC(0x1dd794u);
    // NOP
    // 0x1dd798: 0x27bd0010  addiu       $sp, $sp, 0x10
    PS2X_PC(0x1dd798u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
    // 0x1dd79c: 0x0  nop
    PS2X_PC(0x1dd79cu);
    // NOP
    PS2X_PC_SYNC(0x1dd7a0u);
}
