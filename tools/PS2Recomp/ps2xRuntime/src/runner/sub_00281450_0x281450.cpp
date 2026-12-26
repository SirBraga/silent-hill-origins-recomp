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

// Function: sub_00281450
// Address: 0x281450 - 0x281478
void sub_00281450_0x281450(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00281450_0x281450");
#endif

    PS2X_PC(0x281450u);

    // 0x281450: 0x8f82881c  lw          $v0, -0x77E4($gp)
    PS2X_PC(0x281450u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 28), 4294936604)));
    // 0x281454: 0xa22821  addu        $a1, $a1, $v0
    PS2X_PC(0x281454u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 5), GPR_U32(ctx, 2)));
    // 0x281458: 0x8ca30000  lw          $v1, 0x0($a1)
    PS2X_PC(0x281458u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 5), 0)));
    // 0x28145c: 0x10600003  beqz        $v1, . + 4 + (0x3 << 2)
    PS2X_PC(0x28145Cu);
    {
        const bool branch_taken_0x28145c = (GPR_U64(ctx, 3) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x281460u, 0x28145Cu);
        // 0x281460: 0x823021  addu        $a2, $a0, $v0 (Delay Slot)
        SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 4), GPR_U32(ctx, 2)));
        PS2X_DELAY_END();
        if (branch_taken_0x28145c) {
            PS2X_PC_SYNC(0x28146Cu);
            goto label_28146c;
        }
    }
    PS2X_PC(0x281464u);
    // 0x281464: 0x24020001  addiu       $v0, $zero, 0x1
    PS2X_PC(0x281464u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x281468: 0xacc20000  sw          $v0, 0x0($a2)
    PS2X_PC(0x281468u);
    WRITE32(ADD32(GPR_U32(ctx, 6), 0), GPR_U32(ctx, 2));
label_28146c:
    // 0x28146c: 0x3e00008  jr          $ra
    PS2X_PC(0x28146Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x281470u, 0x28146Cu);
        // 0x281470: 0x80102d  daddu       $v0, $a0, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x28146Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x281474u);
    // 0x281474: 0x0  nop
    PS2X_PC(0x281474u);
    // NOP
    PS2X_PC_SYNC(0x281478u);
}
