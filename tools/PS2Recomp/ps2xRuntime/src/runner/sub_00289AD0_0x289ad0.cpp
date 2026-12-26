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

// Function: sub_00289AD0
// Address: 0x289ad0 - 0x289af0
void sub_00289AD0_0x289ad0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00289AD0_0x289ad0");
#endif

    switch (ctx->pc) {
        case 0x289ae0u: goto label_289ae0;
        default: break;
    }

    PS2X_PC(0x289ad0u);

    // 0x289ad0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x289ad0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x289ad4: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x289ad4u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x289ad8: 0xc0a22a6  jal         func_288A98
    PS2X_PC(0x289AD8u);
    SET_GPR_U32(ctx, 31, 0x289AE0u);
    PS2X_DELAY_BEGIN(0x289ADCu, 0x289AD8u);
    // 0x289adc: 0x8c8400b0  lw          $a0, 0xB0($a0) (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 176)));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x288A98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x288A98u, 0x289AD8u, 0x289AE0u)) {
        return;
    }
    PS2X_PC(0x289AE0u);
label_289ae0:
    // 0x289ae0: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x289ae0u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x289ae4: 0x3e00008  jr          $ra
    PS2X_PC(0x289AE4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x289AE8u, 0x289AE4u);
        // 0x289ae8: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x289AE4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x289AECu);
    // 0x289aec: 0x0  nop
    PS2X_PC(0x289aecu);
    // NOP
    PS2X_PC_SYNC(0x289af0u);
}
