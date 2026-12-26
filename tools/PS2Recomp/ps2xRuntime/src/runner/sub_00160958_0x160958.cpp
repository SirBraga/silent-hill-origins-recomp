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

// Function: sub_00160958
// Address: 0x160958 - 0x160978
void sub_00160958_0x160958(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00160958_0x160958");
#endif

    switch (ctx->pc) {
        case 0x16096cu: goto label_16096c;
        default: break;
    }

    PS2X_PC(0x160958u);

    // 0x160958: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x160958u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x16095c: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x16095cu);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x160960: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x160960u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x160964: 0xc0581ca  jal         func_160728
    PS2X_PC(0x160964u);
    SET_GPR_U32(ctx, 31, 0x16096Cu);
    PS2X_DELAY_BEGIN(0x160968u, 0x160964u);
    // 0x160968: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x160728u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x160728u, 0x160964u, 0x16096Cu)) {
        return;
    }
    PS2X_PC(0x16096Cu);
label_16096c:
    // 0x16096c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x16096cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x160970: 0x3e00008  jr          $ra
    PS2X_PC(0x160970u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x160974u, 0x160970u);
        // 0x160974: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x160970u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x160978u);
}
