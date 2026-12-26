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

// Function: sub_00254448
// Address: 0x254448 - 0x254470
void sub_00254448_0x254448(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00254448_0x254448");
#endif

    PS2X_PC(0x254448u);

    // 0x254448: 0x8ca30000  lw          $v1, 0x0($a1)
    PS2X_PC(0x254448u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 5), 0)));
    // 0x25444c: 0x80102d  daddu       $v0, $a0, $zero
    PS2X_PC(0x25444cu);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x254450: 0x24630001  addiu       $v1, $v1, 0x1
    PS2X_PC(0x254450u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 3), 1));
    // 0x254454: 0x3e00008  jr          $ra
    PS2X_PC(0x254454u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x254458u, 0x254454u);
        // 0x254458: 0xaca30000  sw          $v1, 0x0($a1) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 5), 0), GPR_U32(ctx, 3));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x254454u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x25445Cu);
    // 0x25445c: 0x0  nop
    PS2X_PC(0x25445cu);
    // NOP
    // 0x254460: 0xaca30000  sw          $v1, 0x0($a1)
    PS2X_PC(0x254460u);
    WRITE32(ADD32(GPR_U32(ctx, 5), 0), GPR_U32(ctx, 3));
    // 0x254464: 0x0  nop
    PS2X_PC(0x254464u);
    // NOP
    // 0x254468: 0xaca30000  sw          $v1, 0x0($a1)
    PS2X_PC(0x254468u);
    WRITE32(ADD32(GPR_U32(ctx, 5), 0), GPR_U32(ctx, 3));
    // 0x25446c: 0x0  nop
    PS2X_PC(0x25446cu);
    // NOP
    PS2X_PC_SYNC(0x254470u);
}
