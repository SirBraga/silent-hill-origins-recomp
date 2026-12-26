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

// Function: sub_0017DEA0
// Address: 0x17dea0 - 0x17dec0
void sub_0017DEA0_0x17dea0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0017DEA0_0x17dea0");
#endif

    switch (ctx->pc) {
        case 0x17deb4u: goto label_17deb4;
        default: break;
    }

    PS2X_PC(0x17dea0u);

    // 0x17dea0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x17dea0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x17dea4: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x17dea4u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x17dea8: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x17dea8u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x17deac: 0xc05f716  jal         func_17DC58
    PS2X_PC(0x17DEACu);
    SET_GPR_U32(ctx, 31, 0x17DEB4u);
    PS2X_DELAY_BEGIN(0x17DEB0u, 0x17DEACu);
    // 0x17deb0: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x17DC58u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x17DC58u, 0x17DEACu, 0x17DEB4u)) {
        return;
    }
    PS2X_PC(0x17DEB4u);
label_17deb4:
    // 0x17deb4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x17deb4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x17deb8: 0x3e00008  jr          $ra
    PS2X_PC(0x17DEB8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x17DEBCu, 0x17DEB8u);
        // 0x17debc: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x17DEB8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x17DEC0u);
}
