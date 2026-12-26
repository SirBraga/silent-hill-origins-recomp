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

// Function: sub_00170320
// Address: 0x170320 - 0x170340
void sub_00170320_0x170320(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00170320_0x170320");
#endif

    switch (ctx->pc) {
        case 0x170334u: goto label_170334;
        default: break;
    }

    PS2X_PC(0x170320u);

    // 0x170320: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x170320u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x170324: 0x248400f0  addiu       $a0, $a0, 0xF0
    PS2X_PC(0x170324u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 240));
    // 0x170328: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x170328u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x17032c: 0xc065aa4  jal         func_196A90
    PS2X_PC(0x17032Cu);
    SET_GPR_U32(ctx, 31, 0x170334u);
    PS2X_DELAY_BEGIN(0x170330u, 0x17032Cu);
    // 0x170330: 0x24050001  addiu       $a1, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x196A90u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x196A90u, 0x17032Cu, 0x170334u)) {
        return;
    }
    PS2X_PC(0x170334u);
label_170334:
    // 0x170334: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x170334u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x170338: 0x3e00008  jr          $ra
    PS2X_PC(0x170338u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x17033Cu, 0x170338u);
        // 0x17033c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x170338u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x170340u);
}
