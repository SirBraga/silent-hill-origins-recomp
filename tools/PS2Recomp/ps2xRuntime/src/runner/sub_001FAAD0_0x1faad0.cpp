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

// Function: sub_001FAAD0
// Address: 0x1faad0 - 0x1faae0
void sub_001FAAD0_0x1faad0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001FAAD0_0x1faad0");
#endif

    PS2X_PC(0x1faad0u);

    // 0x1faad0: 0x3c03005c  lui         $v1, 0x5C
    PS2X_PC(0x1faad0u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)92 << 16));
    // 0x1faad4: 0x8c62f5dc  lw          $v0, -0xA24($v1)
    PS2X_PC(0x1faad4u);
    SET_GPR_S32(ctx, 2, (int32_t)FAST_READ32(0x5BF5DCu));
    // 0x1faad8: 0x3e00008  jr          $ra
    PS2X_PC(0x1FAAD8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1FAADCu, 0x1FAAD8u);
        // 0x1faadc: 0xac64f5dc  sw          $a0, -0xA24($v1) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 3), 4294964700), GPR_U32(ctx, 4));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1FAAD8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1FAAE0u);
}
