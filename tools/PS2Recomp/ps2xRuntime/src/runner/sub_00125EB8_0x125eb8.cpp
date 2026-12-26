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

// Function: sub_00125EB8
// Address: 0x125eb8 - 0x125ef0
void sub_00125EB8_0x125eb8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00125EB8_0x125eb8");
#endif

    switch (ctx->pc) {
        case 0x125ee0u: goto label_125ee0;
        default: break;
    }

    PS2X_PC(0x125eb8u);

    // 0x125eb8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x125eb8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x125ebc: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x125ebcu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x125ec0: 0x8c840c70  lw          $a0, 0xC70($a0)
    PS2X_PC(0x125ec0u);
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 3184)));
    // 0x125ec4: 0x10800007  beqz        $a0, . + 4 + (0x7 << 2)
    PS2X_PC(0x125EC4u);
    {
        const bool branch_taken_0x125ec4 = (GPR_U64(ctx, 4) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x125EC8u, 0x125EC4u);
        // 0x125ec8: 0xdfbf0000  ld          $ra, 0x0($sp) (Delay Slot)
        SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
        PS2X_DELAY_END();
        if (branch_taken_0x125ec4) {
            PS2X_PC_SYNC(0x125EE4u);
            goto label_125ee4;
        }
    }
    PS2X_PC(0x125ECCu);
    // 0x125ecc: 0x8c82001c  lw          $v0, 0x1C($a0)
    PS2X_PC(0x125eccu);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 28)));
    // 0x125ed0: 0x10400004  beqz        $v0, . + 4 + (0x4 << 2)
    PS2X_PC(0x125ED0u);
    {
        const bool branch_taken_0x125ed0 = (GPR_U64(ctx, 2) == GPR_U64(ctx, 0));
        if (branch_taken_0x125ed0) {
            PS2X_PC_SYNC(0x125EE4u);
            goto label_125ee4;
        }
    }
    PS2X_PC(0x125ED8u);
    // 0x125ed8: 0xc041346  jal         func_104D18
    PS2X_PC(0x125ED8u);
    SET_GPR_U32(ctx, 31, 0x125EE0u);
    PS2X_PC_SYNC(0x104D18u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x104D18u, 0x125ED8u, 0x125EE0u)) {
        return;
    }
    PS2X_PC(0x125EE0u);
label_125ee0:
    // 0x125ee0: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x125ee0u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
label_125ee4:
    // 0x125ee4: 0x3e00008  jr          $ra
    PS2X_PC(0x125EE4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x125EE8u, 0x125EE4u);
        // 0x125ee8: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x125EE4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x125EECu);
    // 0x125eec: 0x0  nop
    PS2X_PC(0x125eecu);
    // NOP
    PS2X_PC_SYNC(0x125ef0u);
}
