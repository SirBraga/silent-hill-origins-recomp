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

// Function: sub_0021AD20
// Address: 0x21ad20 - 0x21ad30
void sub_0021AD20_0x21ad20(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0021AD20_0x21ad20");
#endif

    PS2X_PC(0x21ad20u);

    // 0x21ad20: 0x3c020001  lui         $v0, 0x1
    PS2X_PC(0x21ad20u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)1 << 16));
    // 0x21ad24: 0x822021  addu        $a0, $a0, $v0
    PS2X_PC(0x21ad24u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), GPR_U32(ctx, 2)));
    // 0x21ad28: 0x3e00008  jr          $ra
    PS2X_PC(0x21AD28u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x21AD2Cu, 0x21AD28u);
        // 0x21ad2c: 0x8c823880  lw          $v0, 0x3880($a0) (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 14464)));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x21AD28u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x21AD30u);
}
