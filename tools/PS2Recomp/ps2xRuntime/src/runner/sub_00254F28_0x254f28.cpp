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

// Function: sub_00254F28
// Address: 0x254f28 - 0x254f40
void sub_00254F28_0x254f28(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00254F28_0x254f28");
#endif

    PS2X_PC(0x254f28u);

    // 0x254f28: 0xaf8485c4  sw          $a0, -0x7A3C($gp)
    PS2X_PC(0x254f28u);
    WRITE32(ADD32(GPR_U32(ctx, 28), 4294936004), GPR_U32(ctx, 4));
    // 0x254f2c: 0x3e00008  jr          $ra
    PS2X_PC(0x254F2Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x254F30u, 0x254F2Cu);
        // 0x254f30: 0xaf8585c8  sw          $a1, -0x7A38($gp) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 28), 4294936008), GPR_U32(ctx, 5));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x254F2Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x254F34u);
    // 0x254f34: 0x0  nop
    PS2X_PC(0x254f34u);
    // NOP
    // 0x254f38: 0xaf85c000  sw          $a1, -0x4000($gp)
    PS2X_PC(0x254f38u);
    WRITE32(ADD32(GPR_U32(ctx, 28), 4294950912), GPR_U32(ctx, 5));
    // 0x254f3c: 0x0  nop
    PS2X_PC(0x254f3cu);
    // NOP
    PS2X_PC_SYNC(0x254f40u);
}
