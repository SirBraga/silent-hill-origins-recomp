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

// Function: sub_001624F0
// Address: 0x1624f0 - 0x162510
void sub_001624F0_0x1624f0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001624F0_0x1624f0");
#endif

    switch (ctx->pc) {
        case 0x162504u: goto label_162504;
        default: break;
    }

    PS2X_PC(0x1624f0u);

    // 0x1624f0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1624f0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1624f4: 0x24040001  addiu       $a0, $zero, 0x1
    PS2X_PC(0x1624f4u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x1624f8: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1624f8u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1624fc: 0xc0588aa  jal         func_1622A8
    PS2X_PC(0x1624FCu);
    SET_GPR_U32(ctx, 31, 0x162504u);
    PS2X_DELAY_BEGIN(0x162500u, 0x1624FCu);
    // 0x162500: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1622A8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1622A8u, 0x1624FCu, 0x162504u)) {
        return;
    }
    PS2X_PC(0x162504u);
label_162504:
    // 0x162504: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x162504u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x162508: 0x3e00008  jr          $ra
    PS2X_PC(0x162508u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x16250Cu, 0x162508u);
        // 0x16250c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x162508u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x162510u);
}
