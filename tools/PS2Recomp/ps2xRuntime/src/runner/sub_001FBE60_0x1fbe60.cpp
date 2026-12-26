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

// Function: sub_001FBE60
// Address: 0x1fbe60 - 0x1fbe80
void sub_001FBE60_0x1fbe60(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001FBE60_0x1fbe60");
#endif

    switch (ctx->pc) {
        case 0x1fbe70u: goto label_1fbe70;
        default: break;
    }

    PS2X_PC(0x1fbe60u);

    // 0x1fbe60: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1fbe60u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1fbe64: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1fbe64u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1fbe68: 0xc07eae0  jal         func_1FAB80
    PS2X_PC(0x1FBE68u);
    SET_GPR_U32(ctx, 31, 0x1FBE70u);
    PS2X_PC_SYNC(0x1FAB80u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FAB80u, 0x1FBE68u, 0x1FBE70u)) {
        return;
    }
    PS2X_PC(0x1FBE70u);
label_1fbe70:
    // 0x1fbe70: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1fbe70u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1fbe74: 0x3e00008  jr          $ra
    PS2X_PC(0x1FBE74u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1FBE78u, 0x1FBE74u);
        // 0x1fbe78: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1FBE74u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1FBE7Cu);
    // 0x1fbe7c: 0x0  nop
    PS2X_PC(0x1fbe7cu);
    // NOP
    PS2X_PC_SYNC(0x1fbe80u);
}
