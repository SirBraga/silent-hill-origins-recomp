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

// Function: sub_0029C1A8
// Address: 0x29c1a8 - 0x29c1c8
void sub_0029C1A8_0x29c1a8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0029C1A8_0x29c1a8");
#endif

    PS2X_PC(0x29c1a8u);

    // 0x29c1a8: 0x8c820000  lw          $v0, 0x0($a0)
    PS2X_PC(0x29c1a8u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 0)));
    // 0x29c1ac: 0x61827  nor         $v1, $zero, $a2
    PS2X_PC(0x29c1acu);
    SET_GPR_U64(ctx, 3, ~(GPR_U64(ctx, 0) | GPR_U64(ctx, 6)));
    // 0x29c1b0: 0xa62824  and         $a1, $a1, $a2
    PS2X_PC(0x29c1b0u);
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 5) & GPR_U64(ctx, 6));
    // 0x29c1b4: 0x431024  and         $v0, $v0, $v1
    PS2X_PC(0x29c1b4u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) & GPR_U64(ctx, 3));
    // 0x29c1b8: 0x451025  or          $v0, $v0, $a1
    PS2X_PC(0x29c1b8u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) | GPR_U64(ctx, 5));
    // 0x29c1bc: 0x3e00008  jr          $ra
    PS2X_PC(0x29C1BCu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x29C1C0u, 0x29C1BCu);
        // 0x29c1c0: 0xac820000  sw          $v0, 0x0($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 0), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x29C1BCu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x29C1C4u);
    // 0x29c1c4: 0x0  nop
    PS2X_PC(0x29c1c4u);
    // NOP
    PS2X_PC_SYNC(0x29c1c8u);
}
