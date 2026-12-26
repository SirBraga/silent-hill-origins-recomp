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

// Function: sub_0017F7C0
// Address: 0x17f7c0 - 0x17f7d0
void sub_0017F7C0_0x17f7c0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0017F7C0_0x17f7c0");
#endif

    PS2X_PC(0x17f7c0u);

    // 0x17f7c0: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x17f7c0u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x17f7c4: 0x3e00008  jr          $ra
    PS2X_PC(0x17F7C4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x17F7C8u, 0x17F7C4u);
        // 0x17f7c8: 0xac448990  sw          $a0, -0x7670($v0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 2), 4294936976), GPR_U32(ctx, 4));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x17F7C4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x17F7CCu);
    // 0x17f7cc: 0x0  nop
    PS2X_PC(0x17f7ccu);
    // NOP
    PS2X_PC_SYNC(0x17f7d0u);
}
