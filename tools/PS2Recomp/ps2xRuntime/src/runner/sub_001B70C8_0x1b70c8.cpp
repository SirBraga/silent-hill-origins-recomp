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

// Function: sub_001B70C8
// Address: 0x1b70c8 - 0x1b70f0
void sub_001B70C8_0x1b70c8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001B70C8_0x1b70c8");
#endif

    switch (ctx->pc) {
        case 0x1b70e0u: goto label_1b70e0;
        default: break;
    }

    PS2X_PC(0x1b70c8u);

    // 0x1b70c8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1b70c8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1b70cc: 0x102d  daddu       $v0, $zero, $zero
    PS2X_PC(0x1b70ccu);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1b70d0: 0x10a00003  beqz        $a1, . + 4 + (0x3 << 2)
    PS2X_PC(0x1B70D0u);
    {
        const bool branch_taken_0x1b70d0 = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1B70D4u, 0x1B70D0u);
        // 0x1b70d4: 0xffbf0000  sd          $ra, 0x0($sp) (Delay Slot)
        WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
        PS2X_DELAY_END();
        if (branch_taken_0x1b70d0) {
            PS2X_PC_SYNC(0x1B70E0u);
            goto label_1b70e0;
        }
    }
    PS2X_PC(0x1B70D8u);
    // 0x1b70d8: 0xc06dc3c  jal         func_1B70F0
    PS2X_PC(0x1B70D8u);
    SET_GPR_U32(ctx, 31, 0x1B70E0u);
    PS2X_PC_SYNC(0x1B70F0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1B70F0u, 0x1B70D8u, 0x1B70E0u)) {
        return;
    }
    PS2X_PC(0x1B70E0u);
label_1b70e0:
    // 0x1b70e0: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1b70e0u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1b70e4: 0x3e00008  jr          $ra
    PS2X_PC(0x1B70E4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1B70E8u, 0x1B70E4u);
        // 0x1b70e8: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1B70E4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1B70ECu);
    // 0x1b70ec: 0x0  nop
    PS2X_PC(0x1b70ecu);
    // NOP
    PS2X_PC_SYNC(0x1b70f0u);
}
