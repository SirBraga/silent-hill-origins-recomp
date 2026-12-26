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

// Function: sub_001F3018
// Address: 0x1f3018 - 0x1f3028
void sub_001F3018_0x1f3018(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001F3018_0x1f3018");
#endif

    PS2X_PC(0x1f3018u);

    // 0x1f3018: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x1f3018u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x1f301c: 0x3e00008  jr          $ra
    PS2X_PC(0x1F301Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1F3020u, 0x1F301Cu);
        // 0x1f3020: 0xac44e970  sw          $a0, -0x1690($v0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 2), 4294961520), GPR_U32(ctx, 4));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1F301Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1F3024u);
    // 0x1f3024: 0x0  nop
    PS2X_PC(0x1f3024u);
    // NOP
    PS2X_PC_SYNC(0x1f3028u);
}
