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

// Function: sub_001F81F0
// Address: 0x1f81f0 - 0x1f8208
void sub_001F81F0_0x1f81f0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001F81F0_0x1f81f0");
#endif

    switch (ctx->pc) {
        case 0x1f81f8u: goto label_1f81f8;
        case 0x1f81fcu: goto label_1f81fc;
        default: break;
    }

    PS2X_PC(0x1f81f0u);

    // 0x1f81f0: 0xc07e4fc  jal         func_1F93F0
    PS2X_PC(0x1F81F0u);
    SET_GPR_U32(ctx, 31, 0x1F81F8u);
    PS2X_PC_SYNC(0x1F93F0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1F93F0u, 0x1F81F0u, 0x1F81F8u)) {
        return;
    }
    PS2X_PC(0x1F81F8u);
label_1f81f8:
    // 0x1f81f8: 0xdfbf0010  ld          $ra, 0x10($sp)
    PS2X_PC(0x1f81f8u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 16)));
label_1f81fc:
    // 0x1f81fc: 0xdfb00000  ld          $s0, 0x0($sp)
    PS2X_PC(0x1f81fcu);
    SET_GPR_U64(ctx, 16, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1f8200: 0x3e00008  jr          $ra
    PS2X_PC(0x1F8200u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1F8204u, 0x1F8200u);
        // 0x1f8204: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1F8200u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1F8208u);
}
