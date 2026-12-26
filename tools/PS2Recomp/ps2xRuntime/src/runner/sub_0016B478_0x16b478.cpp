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

// Function: sub_0016B478
// Address: 0x16b478 - 0x16b498
void sub_0016B478_0x16b478(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0016B478_0x16b478");
#endif

    switch (ctx->pc) {
        case 0x16b48cu: goto label_16b48c;
        default: break;
    }

    PS2X_PC(0x16b478u);

    // 0x16b478: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x16b478u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x16b47c: 0x24040001  addiu       $a0, $zero, 0x1
    PS2X_PC(0x16b47cu);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x16b480: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x16b480u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x16b484: 0xc05aca6  jal         func_16B298
    PS2X_PC(0x16B484u);
    SET_GPR_U32(ctx, 31, 0x16B48Cu);
    PS2X_DELAY_BEGIN(0x16B488u, 0x16B484u);
    // 0x16b488: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x16B298u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x16B298u, 0x16B484u, 0x16B48Cu)) {
        return;
    }
    PS2X_PC(0x16B48Cu);
label_16b48c:
    // 0x16b48c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x16b48cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x16b490: 0x3e00008  jr          $ra
    PS2X_PC(0x16B490u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x16B494u, 0x16B490u);
        // 0x16b494: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x16B490u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x16B498u);
}
