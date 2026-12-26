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

// Function: sub_001FAAF0
// Address: 0x1faaf0 - 0x1fab00
void sub_001FAAF0_0x1faaf0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001FAAF0_0x1faaf0");
#endif

    PS2X_PC(0x1faaf0u);

    // 0x1faaf0: 0x3c02006a  lui         $v0, 0x6A
    PS2X_PC(0x1faaf0u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)106 << 16));
    // 0x1faaf4: 0x3e00008  jr          $ra
    PS2X_PC(0x1FAAF4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1FAAF8u, 0x1FAAF4u);
        // 0x1faaf8: 0x24422e00  addiu       $v0, $v0, 0x2E00 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 11776));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1FAAF4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1FAAFCu);
    // 0x1faafc: 0x0  nop
    PS2X_PC(0x1faafcu);
    // NOP
    PS2X_PC_SYNC(0x1fab00u);
}
