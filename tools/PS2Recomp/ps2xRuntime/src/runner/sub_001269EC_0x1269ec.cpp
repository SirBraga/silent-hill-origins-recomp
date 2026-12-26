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

// Function: sub_001269EC
// Address: 0x1269ec - 0x1269f8
void sub_001269EC_0x1269ec(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001269EC_0x1269ec");
#endif

    PS2X_PC(0x1269ecu);

    // 0x1269ec: 0x24020001  addiu       $v0, $zero, 0x1
    PS2X_PC(0x1269ecu);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x1269f0: 0x3e00008  jr          $ra
    PS2X_PC(0x1269F0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1269F4u, 0x1269F0u);
        // 0x1269f4: 0xaca20f58  sw          $v0, 0xF58($a1) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 5), 3928), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1269F0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1269F8u);
}
