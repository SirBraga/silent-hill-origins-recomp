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

// Function: sub_001D9928
// Address: 0x1d9928 - 0x1d9940
void sub_001D9928_0x1d9928(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001D9928_0x1d9928");
#endif

    PS2X_PC(0x1d9928u);

    // 0x1d9928: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x1d9928u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x1d992c: 0x3e00008  jr          $ra
    PS2X_PC(0x1D992Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1D9930u, 0x1D992Cu);
        // 0x1d9930: 0x24429dd8  addiu       $v0, $v0, -0x6228 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 4294942168));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1D992Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1D9934u);
    // 0x1d9934: 0x0  nop
    PS2X_PC(0x1d9934u);
    // NOP
    // 0x1d9938: 0x27bd0070  addiu       $sp, $sp, 0x70
    PS2X_PC(0x1d9938u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 112));
    // 0x1d993c: 0x0  nop
    PS2X_PC(0x1d993cu);
    // NOP
    PS2X_PC_SYNC(0x1d9940u);
}
