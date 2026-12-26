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

// Function: sub_001F3580
// Address: 0x1f3580 - 0x1f35a0
void sub_001F3580_0x1f3580(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001F3580_0x1f3580");
#endif

    PS2X_PC(0x1f3580u);

    // 0x1f3580: 0x3c030034  lui         $v1, 0x34
    PS2X_PC(0x1f3580u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)52 << 16));
    // 0x1f3584: 0x3e00008  jr          $ra
    PS2X_PC(0x1F3584u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1F3588u, 0x1F3584u);
        // 0x1f3588: 0x8c62eac4  lw          $v0, -0x153C($v1) (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 3), 4294961860)));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1F3584u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1F358Cu);
    // 0x1f358c: 0x0  nop
    PS2X_PC(0x1f358cu);
    // NOP
    // 0x1f3590: 0xac440000  sw          $a0, 0x0($v0)
    PS2X_PC(0x1f3590u);
    WRITE32(ADD32(GPR_U32(ctx, 2), 0), GPR_U32(ctx, 4));
    // 0x1f3594: 0x0  nop
    PS2X_PC(0x1f3594u);
    // NOP
    // 0x1f3598: 0x8c620000  lw          $v0, 0x0($v1)
    PS2X_PC(0x1f3598u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 3), 0)));
    // 0x1f359c: 0x0  nop
    PS2X_PC(0x1f359cu);
    // NOP
    PS2X_PC_SYNC(0x1f35a0u);
}
