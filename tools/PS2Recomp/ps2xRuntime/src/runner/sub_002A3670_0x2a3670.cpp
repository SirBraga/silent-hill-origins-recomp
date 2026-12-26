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

// Function: sub_002A3670
// Address: 0x2a3670 - 0x2a3690
void sub_002A3670_0x2a3670(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002A3670_0x2a3670");
#endif

    switch (ctx->pc) {
        case 0x2a3680u: goto label_2a3680;
        default: break;
    }

    PS2X_PC(0x2a3670u);

    // 0x2a3670: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2a3670u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2a3674: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2a3674u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2a3678: 0xc0c8684  jal         func_321A10
    PS2X_PC(0x2A3678u);
    SET_GPR_U32(ctx, 31, 0x2A3680u);
    PS2X_DELAY_BEGIN(0x2A367Cu, 0x2A3678u);
    // 0x2a367c: 0x8c840038  lw          $a0, 0x38($a0) (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 56)));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x321A10u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x321A10u, 0x2A3678u, 0x2A3680u)) {
        return;
    }
    PS2X_PC(0x2A3680u);
label_2a3680:
    // 0x2a3680: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2a3680u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2a3684: 0x3e00008  jr          $ra
    PS2X_PC(0x2A3684u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2A3688u, 0x2A3684u);
        // 0x2a3688: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2A3684u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2A368Cu);
    // 0x2a368c: 0x0  nop
    PS2X_PC(0x2a368cu);
    // NOP
    PS2X_PC_SYNC(0x2a3690u);
}
