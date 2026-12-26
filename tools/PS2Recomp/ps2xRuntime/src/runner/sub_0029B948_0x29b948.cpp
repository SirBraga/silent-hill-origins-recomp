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

// Function: sub_0029B948
// Address: 0x29b948 - 0x29b970
void sub_0029B948_0x29b948(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0029B948_0x29b948");
#endif

    switch (ctx->pc) {
        case 0x29b958u: goto label_29b958;
        default: break;
    }

    PS2X_PC(0x29b948u);

    // 0x29b948: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x29b948u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x29b94c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x29b94cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x29b950: 0xc0c489a  jal         func_312268
    PS2X_PC(0x29B950u);
    SET_GPR_U32(ctx, 31, 0x29B958u);
    PS2X_PC_SYNC(0x312268u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x312268u, 0x29B950u, 0x29B958u)) {
        return;
    }
    PS2X_PC(0x29B958u);
label_29b958:
    // 0x29b958: 0x24030005  addiu       $v1, $zero, 0x5
    PS2X_PC(0x29b958u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 5));
    // 0x29b95c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x29b95cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x29b960: 0xac430000  sw          $v1, 0x0($v0)
    PS2X_PC(0x29b960u);
    WRITE32(ADD32(GPR_U32(ctx, 2), 0), GPR_U32(ctx, 3));
    // 0x29b964: 0x2402ffff  addiu       $v0, $zero, -0x1
    PS2X_PC(0x29b964u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 4294967295));
    // 0x29b968: 0x3e00008  jr          $ra
    PS2X_PC(0x29B968u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x29B96Cu, 0x29B968u);
        // 0x29b96c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x29B968u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x29B970u);
}
