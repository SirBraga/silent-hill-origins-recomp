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

// Function: sub_002A9F80
// Address: 0x2a9f80 - 0x2a9fa8
void sub_002A9F80_0x2a9f80(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002A9F80_0x2a9f80");
#endif

    switch (ctx->pc) {
        case 0x2a9f80u: goto label_2a9f80;
        case 0x2a9f84u: goto label_2a9f84;
        case 0x2a9f88u: goto label_2a9f88;
        case 0x2a9f8cu: goto label_2a9f8c;
        case 0x2a9f90u: goto label_2a9f90;
        case 0x2a9f94u: goto label_2a9f94;
        case 0x2a9f98u: goto label_2a9f98;
        case 0x2a9f9cu: goto label_2a9f9c;
        case 0x2a9fa0u: goto label_2a9fa0;
        case 0x2a9fa4u: goto label_2a9fa4;
        default: break;
    }

    PS2X_PC(0x2a9f80u);

label_2a9f80:
    // 0x2a9f80: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2a9f80u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
label_2a9f84:
    // 0x2a9f84: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2a9f84u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
label_2a9f88:
    // 0x2a9f88: 0x8c83005c  lw          $v1, 0x5C($a0)
    PS2X_PC(0x2a9f88u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 92)));
label_2a9f8c:
    // 0x2a9f8c: 0x8c620010  lw          $v0, 0x10($v1)
    PS2X_PC_SYNC(0x2a9f8cu);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 3), 16)));
label_2a9f90:
    // 0x2a9f90: 0x40f809  jalr        $v0
label_2a9f94:
    if (ctx->pc == 0x2A9F94u) {
        PS2X_PC_SYNC(0x2A9F98u);
        goto label_2a9f98;
    }
    PS2X_PC(0x2A9F90u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 2);
        SET_GPR_U32(ctx, 31, 0x2A9F98u);
        ctx->pc = jumpTarget;
        if (!runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2A9F90u, 0x2A9F98u, PS2Runtime::GuestBranchKind::IndirectCall, "JALR")) {
            return;
        }
    }
    PS2X_PC(0x2A9F98u);
label_2a9f98:
    // 0x2a9f98: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC_SYNC(0x2a9f98u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
label_2a9f9c:
    // 0x2a9f9c: 0x3e00008  jr          $ra
label_2a9fa0:
    if (ctx->pc == 0x2A9FA0u) {
        PS2X_DELAY_BEGIN(0x2A9FA0u, 0x2A9F9Cu);
        // 0x2a9fa0: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        PS2X_PC_SYNC(0x2A9FA4u);
        goto label_2a9fa4;
    }
    PS2X_PC(0x2A9F9Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2A9FA0u, 0x2A9F9Cu);
        // 0x2a9fa0: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2A9F9Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2A9FA4u);
label_2a9fa4:
    // 0x2a9fa4: 0x0  nop
    PS2X_PC(0x2a9fa4u);
    // NOP
    PS2X_PC_SYNC(0x2a9fa8u);
}
