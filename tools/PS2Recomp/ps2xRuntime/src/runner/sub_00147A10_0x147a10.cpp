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

// Function: sub_00147A10
// Address: 0x147a10 - 0x147a30
void sub_00147A10_0x147a10(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00147A10_0x147a10");
#endif

    switch (ctx->pc) {
        case 0x147a20u: goto label_147a20;
        default: break;
    }

    PS2X_PC(0x147a10u);

    // 0x147a10: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x147a10u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x147a14: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x147a14u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x147a18: 0xc04ee86  jal         func_13BA18
    PS2X_PC(0x147A18u);
    SET_GPR_U32(ctx, 31, 0x147A20u);
    PS2X_PC_SYNC(0x13BA18u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x13BA18u, 0x147A18u, 0x147A20u)) {
        return;
    }
    PS2X_PC(0x147A20u);
label_147a20:
    // 0x147a20: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x147a20u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x147a24: 0x3e00008  jr          $ra
    PS2X_PC(0x147A24u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x147A28u, 0x147A24u);
        // 0x147a28: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x147A24u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x147A2Cu);
    // 0x147a2c: 0x0  nop
    PS2X_PC(0x147a2cu);
    // NOP
    PS2X_PC_SYNC(0x147a30u);
}
