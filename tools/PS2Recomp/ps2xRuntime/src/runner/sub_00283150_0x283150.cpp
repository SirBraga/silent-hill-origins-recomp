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

// Function: sub_00283150
// Address: 0x283150 - 0x283170
void sub_00283150_0x283150(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00283150_0x283150");
#endif

    PS2X_PC(0x283150u);

    // 0x283150: 0x3c020068  lui         $v0, 0x68
    PS2X_PC(0x283150u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)104 << 16));
    // 0x283154: 0x8c46e6e4  lw          $a2, -0x191C($v0)
    PS2X_PC(0x283154u);
    SET_GPR_S32(ctx, 6, (int32_t)FAST_READ32(0x67E6E4u));
    // 0x283158: 0x80102d  daddu       $v0, $a0, $zero
    PS2X_PC(0x283158u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x28315c: 0xa62821  addu        $a1, $a1, $a2
    PS2X_PC(0x28315cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 5), GPR_U32(ctx, 6)));
    // 0x283160: 0x862021  addu        $a0, $a0, $a2
    PS2X_PC(0x283160u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), GPR_U32(ctx, 6)));
    // 0x283164: 0x8ca30000  lw          $v1, 0x0($a1)
    PS2X_PC(0x283164u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 5), 0)));
    // 0x283168: 0x3e00008  jr          $ra
    PS2X_PC(0x283168u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x28316Cu, 0x283168u);
        // 0x28316c: 0xac830000  sw          $v1, 0x0($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 0), GPR_U32(ctx, 3));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x283168u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x283170u);
}
