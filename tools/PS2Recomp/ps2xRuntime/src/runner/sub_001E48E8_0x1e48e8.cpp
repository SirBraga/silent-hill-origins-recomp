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

// Function: sub_001E48E8
// Address: 0x1e48e8 - 0x1e48f8
void sub_001E48E8_0x1e48e8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001E48E8_0x1e48e8");
#endif

    PS2X_PC(0x1e48e8u);

    // 0x1e48e8: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x1e48e8u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x1e48ec: 0x3e00008  jr          $ra
    PS2X_PC(0x1E48ECu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1E48F0u, 0x1E48ECu);
        // 0x1e48f0: 0xac44e710  sw          $a0, -0x18F0($v0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 2), 4294960912), GPR_U32(ctx, 4));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1E48ECu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1E48F4u);
    // 0x1e48f4: 0x0  nop
    PS2X_PC(0x1e48f4u);
    // NOP
    PS2X_PC_SYNC(0x1e48f8u);
}
