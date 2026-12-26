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

// Function: sub_002F9C30
// Address: 0x2f9c30 - 0x2f9c48
void sub_002F9C30_0x2f9c30(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002F9C30_0x2f9c30");
#endif

    PS2X_PC(0x2f9c30u);

    // 0x2f9c30: 0xac85000c  sw          $a1, 0xC($a0)
    PS2X_PC(0x2f9c30u);
    WRITE32(ADD32(GPR_U32(ctx, 4), 12), GPR_U32(ctx, 5));
    // 0x2f9c34: 0xac860004  sw          $a2, 0x4($a0)
    PS2X_PC(0x2f9c34u);
    WRITE32(ADD32(GPR_U32(ctx, 4), 4), GPR_U32(ctx, 6));
    // 0x2f9c38: 0xac850000  sw          $a1, 0x0($a0)
    PS2X_PC(0x2f9c38u);
    WRITE32(ADD32(GPR_U32(ctx, 4), 0), GPR_U32(ctx, 5));
    // 0x2f9c3c: 0x3e00008  jr          $ra
    PS2X_PC(0x2F9C3Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2F9C40u, 0x2F9C3Cu);
        // 0x2f9c40: 0xac850008  sw          $a1, 0x8($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 8), GPR_U32(ctx, 5));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2F9C3Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2F9C44u);
    // 0x2f9c44: 0x0  nop
    PS2X_PC(0x2f9c44u);
    // NOP
    PS2X_PC_SYNC(0x2f9c48u);
}
