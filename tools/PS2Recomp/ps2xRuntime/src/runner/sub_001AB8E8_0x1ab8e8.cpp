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

// Function: sub_001AB8E8
// Address: 0x1ab8e8 - 0x1ab908
void sub_001AB8E8_0x1ab8e8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001AB8E8_0x1ab8e8");
#endif

    PS2X_PC(0x1ab8e8u);

    // 0x1ab8e8: 0x80102d  daddu       $v0, $a0, $zero
    PS2X_PC(0x1ab8e8u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1ab8ec: 0xac800000  sw          $zero, 0x0($a0)
    PS2X_PC(0x1ab8ecu);
    WRITE32(ADD32(GPR_U32(ctx, 4), 0), GPR_U32(ctx, 0));
    // 0x1ab8f0: 0xac800004  sw          $zero, 0x4($a0)
    PS2X_PC(0x1ab8f0u);
    WRITE32(ADD32(GPR_U32(ctx, 4), 4), GPR_U32(ctx, 0));
    // 0x1ab8f4: 0x3e00008  jr          $ra
    PS2X_PC(0x1AB8F4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1AB8F8u, 0x1AB8F4u);
        // 0x1ab8f8: 0xac800008  sw          $zero, 0x8($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 8), GPR_U32(ctx, 0));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1AB8F4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1AB8FCu);
    // 0x1ab8fc: 0x0  nop
    PS2X_PC(0x1ab8fcu);
    // NOP
    // 0x1ab900: 0x27bd0010  addiu       $sp, $sp, 0x10
    PS2X_PC(0x1ab900u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
    // 0x1ab904: 0x0  nop
    PS2X_PC(0x1ab904u);
    // NOP
    PS2X_PC_SYNC(0x1ab908u);
}
