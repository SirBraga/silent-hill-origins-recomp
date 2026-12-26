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

// Function: sub_0030FAA8
// Address: 0x30faa8 - 0x30fac8
void sub_0030FAA8_0x30faa8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0030FAA8_0x30faa8");
#endif

    switch (ctx->pc) {
        case 0x30fab8u: goto label_30fab8;
        default: break;
    }

    PS2X_PC(0x30faa8u);

    // 0x30faa8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x30faa8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x30faac: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x30faacu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x30fab0: 0xc0aa890  jal         func_2AA240
    PS2X_PC(0x30FAB0u);
    SET_GPR_U32(ctx, 31, 0x30FAB8u);
    PS2X_PC_SYNC(0x2AA240u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2AA240u, 0x30FAB0u, 0x30FAB8u)) {
        return;
    }
    PS2X_PC(0x30FAB8u);
label_30fab8:
    // 0x30fab8: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x30fab8u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x30fabc: 0x3e00008  jr          $ra
    PS2X_PC(0x30FABCu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x30FAC0u, 0x30FABCu);
        // 0x30fac0: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x30FABCu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x30FAC4u);
    // 0x30fac4: 0x0  nop
    PS2X_PC(0x30fac4u);
    // NOP
    PS2X_PC_SYNC(0x30fac8u);
}
