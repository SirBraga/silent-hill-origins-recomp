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

// Function: sub_0010E398
// Address: 0x10e398 - 0x10e3b0
void sub_0010E398_0x10e398(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0010E398_0x10e398");
#endif

    PS2X_PC(0x10e398u);

    // 0x10e398: 0x8c82000c  lw          $v0, 0xC($a0)
    PS2X_PC(0x10e398u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 12)));
    // 0x10e39c: 0x14400002  bnez        $v0, . + 4 + (0x2 << 2)
    PS2X_PC(0x10E39Cu);
    {
        const bool branch_taken_0x10e39c = (GPR_U64(ctx, 2) != GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x10E3A0u, 0x10E39Cu);
        // 0x10e3a0: 0x24020001  addiu       $v0, $zero, 0x1 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
        PS2X_DELAY_END();
        if (branch_taken_0x10e39c) {
            PS2X_PC_SYNC(0x10E3A8u);
            goto label_10e3a8;
        }
    }
    PS2X_PC(0x10E3A4u);
    // 0x10e3a4: 0xac82000c  sw          $v0, 0xC($a0)
    PS2X_PC(0x10e3a4u);
    WRITE32(ADD32(GPR_U32(ctx, 4), 12), GPR_U32(ctx, 2));
label_10e3a8:
    // 0x10e3a8: 0x3e00008  jr          $ra
    PS2X_PC(0x10E3A8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x10E3A8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x10E3B0u);
}
