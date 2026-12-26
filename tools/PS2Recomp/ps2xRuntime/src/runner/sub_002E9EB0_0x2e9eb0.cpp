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

// Function: sub_002E9EB0
// Address: 0x2e9eb0 - 0x2e9ec8
void sub_002E9EB0_0x2e9eb0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002E9EB0_0x2e9eb0");
#endif

    PS2X_PC(0x2e9eb0u);

    // 0x2e9eb0: 0x80102d  daddu       $v0, $a0, $zero
    PS2X_PC(0x2e9eb0u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x2e9eb4: 0xaca00008  sw          $zero, 0x8($a1)
    PS2X_PC(0x2e9eb4u);
    WRITE32(ADD32(GPR_U32(ctx, 5), 8), GPR_U32(ctx, 0));
    // 0x2e9eb8: 0xaca00000  sw          $zero, 0x0($a1)
    PS2X_PC(0x2e9eb8u);
    WRITE32(ADD32(GPR_U32(ctx, 5), 0), GPR_U32(ctx, 0));
    // 0x2e9ebc: 0x3e00008  jr          $ra
    PS2X_PC(0x2E9EBCu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2E9EC0u, 0x2E9EBCu);
        // 0x2e9ec0: 0xaca00004  sw          $zero, 0x4($a1) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 5), 4), GPR_U32(ctx, 0));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2E9EBCu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2E9EC4u);
    // 0x2e9ec4: 0x0  nop
    PS2X_PC(0x2e9ec4u);
    // NOP
    PS2X_PC_SYNC(0x2e9ec8u);
}
