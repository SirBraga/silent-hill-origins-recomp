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

// Function: sub_0029F3F8
// Address: 0x29f3f8 - 0x29f418
void sub_0029F3F8_0x29f3f8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0029F3F8_0x29f3f8");
#endif

    switch (ctx->pc) {
        case 0x29f408u: goto label_29f408;
        default: break;
    }

    PS2X_PC(0x29f3f8u);

    // 0x29f3f8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x29f3f8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x29f3fc: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x29f3fcu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x29f400: 0xc0a8c98  jal         func_2A3260
    PS2X_PC(0x29F400u);
    SET_GPR_U32(ctx, 31, 0x29F408u);
    PS2X_PC_SYNC(0x2A3260u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2A3260u, 0x29F400u, 0x29F408u)) {
        return;
    }
    PS2X_PC(0x29F408u);
label_29f408:
    // 0x29f408: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x29f408u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x29f40c: 0x3e00008  jr          $ra
    PS2X_PC(0x29F40Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x29F410u, 0x29F40Cu);
        // 0x29f410: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x29F40Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x29F414u);
    // 0x29f414: 0x0  nop
    PS2X_PC(0x29f414u);
    // NOP
    PS2X_PC_SYNC(0x29f418u);
}
