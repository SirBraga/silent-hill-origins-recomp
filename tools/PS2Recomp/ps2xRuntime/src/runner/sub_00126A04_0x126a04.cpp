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

// Function: sub_00126A04
// Address: 0x126a04 - 0x126a10
void sub_00126A04_0x126a04(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00126A04_0x126a04");
#endif

    PS2X_PC(0x126a04u);

    // 0x126a04: 0x24020003  addiu       $v0, $zero, 0x3
    PS2X_PC(0x126a04u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 3));
    // 0x126a08: 0x3e00008  jr          $ra
    PS2X_PC(0x126A08u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x126A0Cu, 0x126A08u);
        // 0x126a0c: 0xaca20f58  sw          $v0, 0xF58($a1) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 5), 3928), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x126A08u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x126A10u);
}
