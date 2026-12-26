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

// Function: sub_001A2698
// Address: 0x1a2698 - 0x1a26c0
void sub_001A2698_0x1a2698(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001A2698_0x1a2698");
#endif

    switch (ctx->pc) {
        case 0x1a26b0u: goto label_1a26b0;
        default: break;
    }

    PS2X_PC(0x1a2698u);

    // 0x1a2698: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1a2698u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1a269c: 0x24851230  addiu       $a1, $a0, 0x1230
    PS2X_PC(0x1a269cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 4), 4656));
    // 0x1a26a0: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1a26a0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1a26a4: 0xac801334  sw          $zero, 0x1334($a0)
    PS2X_PC(0x1a26a4u);
    WRITE32(ADD32(GPR_U32(ctx, 4), 4916), GPR_U32(ctx, 0));
    // 0x1a26a8: 0xc06abe4  jal         func_1AAF90
    PS2X_PC(0x1A26A8u);
    SET_GPR_U32(ctx, 31, 0x1A26B0u);
    PS2X_DELAY_BEGIN(0x1A26ACu, 0x1A26A8u);
    // 0x1a26ac: 0x24840010  addiu       $a0, $a0, 0x10 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 16));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1AAF90u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1AAF90u, 0x1A26A8u, 0x1A26B0u)) {
        return;
    }
    PS2X_PC(0x1A26B0u);
label_1a26b0:
    // 0x1a26b0: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1a26b0u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1a26b4: 0x3e00008  jr          $ra
    PS2X_PC(0x1A26B4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1A26B8u, 0x1A26B4u);
        // 0x1a26b8: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1A26B4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1A26BCu);
    // 0x1a26bc: 0x0  nop
    PS2X_PC(0x1a26bcu);
    // NOP
    PS2X_PC_SYNC(0x1a26c0u);
}
