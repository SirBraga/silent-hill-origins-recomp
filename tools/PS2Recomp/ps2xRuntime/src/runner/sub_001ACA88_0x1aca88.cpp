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

// Function: sub_001ACA88
// Address: 0x1aca88 - 0x1acaa0
void sub_001ACA88_0x1aca88(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001ACA88_0x1aca88");
#endif

    PS2X_PC(0x1aca88u);

    // 0x1aca88: 0x3c03006a  lui         $v1, 0x6A
    PS2X_PC(0x1aca88u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)106 << 16));
    // 0x1aca8c: 0x80102d  daddu       $v0, $a0, $zero
    PS2X_PC(0x1aca8cu);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1aca90: 0x2463b820  addiu       $v1, $v1, -0x47E0
    PS2X_PC(0x1aca90u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 3), 4294948896));
    // 0x1aca94: 0x3e00008  jr          $ra
    PS2X_PC(0x1ACA94u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1ACA98u, 0x1ACA94u);
        // 0x1aca98: 0xac830000  sw          $v1, 0x0($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 0), GPR_U32(ctx, 3));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1ACA94u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1ACA9Cu);
    // 0x1aca9c: 0x0  nop
    PS2X_PC(0x1aca9cu);
    // NOP
    PS2X_PC_SYNC(0x1acaa0u);
}
