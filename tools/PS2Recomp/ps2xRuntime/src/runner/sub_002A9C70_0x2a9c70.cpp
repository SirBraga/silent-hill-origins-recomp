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

// Function: sub_002A9C70
// Address: 0x2a9c70 - 0x2a9c80
void sub_002A9C70_0x2a9c70(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002A9C70_0x2a9c70");
#endif

    PS2X_PC(0x2a9c70u);

    // 0x2a9c70: 0x3e00008  jr          $ra
    PS2X_PC(0x2A9C70u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2A9C74u, 0x2A9C70u);
        // 0x2a9c74: 0xa485005a  sh          $a1, 0x5A($a0) (Delay Slot)
        WRITE16(ADD32(GPR_U32(ctx, 4), 90), (uint16_t)GPR_U32(ctx, 5));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2A9C70u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2A9C78u);
    // 0x2a9c78: 0x24420058  addiu       $v0, $v0, 0x58
    PS2X_PC(0x2a9c78u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 88));
    // 0x2a9c7c: 0x0  nop
    PS2X_PC(0x2a9c7cu);
    // NOP
    PS2X_PC_SYNC(0x2a9c80u);
}
