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

// Function: sub_0029F4E8
// Address: 0x29f4e8 - 0x29f508
void sub_0029F4E8_0x29f4e8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0029F4E8_0x29f4e8");
#endif

    switch (ctx->pc) {
        case 0x29f4f8u: goto label_29f4f8;
        default: break;
    }

    PS2X_PC(0x29f4e8u);

    // 0x29f4e8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x29f4e8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x29f4ec: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x29f4ecu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x29f4f0: 0xc0a8dac  jal         func_2A36B0
    PS2X_PC(0x29F4F0u);
    SET_GPR_U32(ctx, 31, 0x29F4F8u);
    PS2X_PC_SYNC(0x2A36B0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2A36B0u, 0x29F4F0u, 0x29F4F8u)) {
        return;
    }
    PS2X_PC(0x29F4F8u);
label_29f4f8:
    // 0x29f4f8: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x29f4f8u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x29f4fc: 0x3e00008  jr          $ra
    PS2X_PC(0x29F4FCu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x29F500u, 0x29F4FCu);
        // 0x29f500: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x29F4FCu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x29F504u);
    // 0x29f504: 0x0  nop
    PS2X_PC(0x29f504u);
    // NOP
    PS2X_PC_SYNC(0x29f508u);
}
