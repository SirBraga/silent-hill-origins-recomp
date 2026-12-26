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

// Function: sub_0019D6D0
// Address: 0x19d6d0 - 0x19d6e0
void sub_0019D6D0_0x19d6d0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0019D6D0_0x19d6d0");
#endif

    PS2X_PC(0x19d6d0u);

    // 0x19d6d0: 0x3c02006a  lui         $v0, 0x6A
    PS2X_PC(0x19d6d0u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)106 << 16));
    // 0x19d6d4: 0x3e00008  jr          $ra
    PS2X_PC(0x19D6D4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x19D6D8u, 0x19D6D4u);
        // 0x19d6d8: 0x2442a3d8  addiu       $v0, $v0, -0x5C28 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 4294943704));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x19D6D4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x19D6DCu);
    // 0x19d6dc: 0x0  nop
    PS2X_PC(0x19d6dcu);
    // NOP
    PS2X_PC_SYNC(0x19d6e0u);
}
