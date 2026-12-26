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

// Function: sub_001F84E8
// Address: 0x1f84e8 - 0x1f8510
void sub_001F84E8_0x1f84e8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001F84E8_0x1f84e8");
#endif

    switch (ctx->pc) {
        case 0x1f84e8u: goto label_1f84e8;
        case 0x1f84ecu: goto label_1f84ec;
        case 0x1f84f0u: goto label_1f84f0;
        case 0x1f84f4u: goto label_1f84f4;
        case 0x1f84f8u: goto label_1f84f8;
        case 0x1f84fcu: goto label_1f84fc;
        case 0x1f8500u: goto label_1f8500;
        case 0x1f8504u: goto label_1f8504;
        case 0x1f8508u: goto label_1f8508;
        case 0x1f850cu: goto label_1f850c;
        default: break;
    }

    PS2X_PC(0x1f84e8u);

label_1f84e8:
    // 0x1f84e8: 0x3c03005c  lui         $v1, 0x5C
    PS2X_PC(0x1f84e8u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)92 << 16));
label_1f84ec:
    // 0x1f84ec: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1f84ecu);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
label_1f84f0:
    // 0x1f84f0: 0x8c62ec54  lw          $v0, -0x13AC($v1)
    PS2X_PC(0x1f84f0u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 3), 4294962260)));
label_1f84f4:
    // 0x1f84f4: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC_SYNC(0x1f84f4u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
label_1f84f8:
    // 0x1f84f8: 0x40f809  jalr        $v0
label_1f84fc:
    if (ctx->pc == 0x1F84FCu) {
        PS2X_PC_SYNC(0x1F8500u);
        goto label_1f8500;
    }
    PS2X_PC(0x1F84F8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 2);
        SET_GPR_U32(ctx, 31, 0x1F8500u);
        ctx->pc = jumpTarget;
        if (!runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1F84F8u, 0x1F8500u, PS2Runtime::GuestBranchKind::IndirectCall, "JALR")) {
            return;
        }
    }
    PS2X_PC(0x1F8500u);
label_1f8500:
    // 0x1f8500: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC_SYNC(0x1f8500u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
label_1f8504:
    // 0x1f8504: 0x3e00008  jr          $ra
label_1f8508:
    if (ctx->pc == 0x1F8508u) {
        PS2X_DELAY_BEGIN(0x1F8508u, 0x1F8504u);
        // 0x1f8508: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        PS2X_PC_SYNC(0x1F850Cu);
        goto label_1f850c;
    }
    PS2X_PC(0x1F8504u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1F8508u, 0x1F8504u);
        // 0x1f8508: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1F8504u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1F850Cu);
label_1f850c:
    // 0x1f850c: 0x0  nop
    PS2X_PC(0x1f850cu);
    // NOP
    PS2X_PC_SYNC(0x1f8510u);
}
