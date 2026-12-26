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

// Function: sub_001544F0
// Address: 0x1544f0 - 0x154510
void sub_001544F0_0x1544f0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001544F0_0x1544f0");
#endif

    switch (ctx->pc) {
        case 0x154504u: goto label_154504;
        default: break;
    }

    PS2X_PC(0x1544f0u);

    // 0x1544f0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1544f0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1544f4: 0x24040001  addiu       $a0, $zero, 0x1
    PS2X_PC(0x1544f4u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x1544f8: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1544f8u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1544fc: 0xc055052  jal         func_154148
    PS2X_PC(0x1544FCu);
    SET_GPR_U32(ctx, 31, 0x154504u);
    PS2X_DELAY_BEGIN(0x154500u, 0x1544FCu);
    // 0x154500: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x154148u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x154148u, 0x1544FCu, 0x154504u)) {
        return;
    }
    PS2X_PC(0x154504u);
label_154504:
    // 0x154504: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x154504u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x154508: 0x3e00008  jr          $ra
    PS2X_PC(0x154508u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x15450Cu, 0x154508u);
        // 0x15450c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x154508u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x154510u);
}
