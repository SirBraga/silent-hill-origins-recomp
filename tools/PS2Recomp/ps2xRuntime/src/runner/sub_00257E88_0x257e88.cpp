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

// Function: sub_00257E88
// Address: 0x257e88 - 0x257eb0
void sub_00257E88_0x257e88(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00257E88_0x257e88");
#endif

    switch (ctx->pc) {
        case 0x257ea4u: goto label_257ea4;
        default: break;
    }

    PS2X_PC(0x257e88u);

    // 0x257e88: 0xa0302d  daddu       $a2, $a1, $zero
    PS2X_PC(0x257e88u);
    SET_GPR_U64(ctx, 6, (uint64_t)GPR_U64(ctx, 5) + (uint64_t)GPR_U64(ctx, 0));
    // 0x257e8c: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x257e8cu);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x257e90: 0x80282d  daddu       $a1, $a0, $zero
    PS2X_PC(0x257e90u);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x257e94: 0x3c02005c  lui         $v0, 0x5C
    PS2X_PC(0x257e94u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)92 << 16));
    // 0x257e98: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x257e98u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x257e9c: 0xc0936fa  jal         func_24DBE8
    PS2X_PC(0x257E9Cu);
    SET_GPR_U32(ctx, 31, 0x257EA4u);
    PS2X_DELAY_BEGIN(0x257EA0u, 0x257E9Cu);
    // 0x257ea0: 0x24441240  addiu       $a0, $v0, 0x1240 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 2), 4672));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x24DBE8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x24DBE8u, 0x257E9Cu, 0x257EA4u)) {
        return;
    }
    PS2X_PC(0x257EA4u);
label_257ea4:
    // 0x257ea4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x257ea4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x257ea8: 0x3e00008  jr          $ra
    PS2X_PC(0x257EA8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x257EACu, 0x257EA8u);
        // 0x257eac: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x257EA8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x257EB0u);
}
