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

// Function: sub_00151F50
// Address: 0x151f50 - 0x151f70
void sub_00151F50_0x151f50(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00151F50_0x151f50");
#endif

    switch (ctx->pc) {
        case 0x151f60u: goto label_151f60;
        default: break;
    }

    PS2X_PC(0x151f50u);

    // 0x151f50: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x151f50u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x151f54: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x151f54u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x151f58: 0xc07cc74  jal         func_1F31D0
    PS2X_PC(0x151F58u);
    SET_GPR_U32(ctx, 31, 0x151F60u);
    PS2X_PC_SYNC(0x1F31D0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1F31D0u, 0x151F58u, 0x151F60u)) {
        return;
    }
    PS2X_PC(0x151F60u);
label_151f60:
    // 0x151f60: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x151f60u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x151f64: 0x3e00008  jr          $ra
    PS2X_PC(0x151F64u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x151F68u, 0x151F64u);
        // 0x151f68: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x151F64u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x151F6Cu);
    // 0x151f6c: 0x0  nop
    PS2X_PC(0x151f6cu);
    // NOP
    PS2X_PC_SYNC(0x151f70u);
}
