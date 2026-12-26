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

// Function: sub_001DFA18
// Address: 0x1dfa18 - 0x1dfa30
void sub_001DFA18_0x1dfa18(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001DFA18_0x1dfa18");
#endif

    PS2X_PC(0x1dfa18u);

    // 0x1dfa18: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x1dfa18u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x1dfa1c: 0x8c43e6d0  lw          $v1, -0x1930($v0)
    PS2X_PC(0x1dfa1cu);
    SET_GPR_S32(ctx, 3, (int32_t)FAST_READ32(0x33E6D0u));
    // 0x1dfa20: 0x832021  addu        $a0, $a0, $v1
    PS2X_PC(0x1dfa20u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), GPR_U32(ctx, 3)));
    // 0x1dfa24: 0x3e00008  jr          $ra
    PS2X_PC(0x1DFA24u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1DFA28u, 0x1DFA24u);
        // 0x1dfa28: 0x8c820000  lw          $v0, 0x0($a0) (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 0)));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1DFA24u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1DFA2Cu);
    // 0x1dfa2c: 0x0  nop
    PS2X_PC(0x1dfa2cu);
    // NOP
    PS2X_PC_SYNC(0x1dfa30u);
}
