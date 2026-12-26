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

// Function: sub_001FAF68
// Address: 0x1faf68 - 0x1faf88
void sub_001FAF68_0x1faf68(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001FAF68_0x1faf68");
#endif

    switch (ctx->pc) {
        case 0x1faf78u: goto label_1faf78;
        default: break;
    }

    PS2X_PC(0x1faf68u);

    // 0x1faf68: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1faf68u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1faf6c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1faf6cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1faf70: 0xc07eae0  jal         func_1FAB80
    PS2X_PC(0x1FAF70u);
    SET_GPR_U32(ctx, 31, 0x1FAF78u);
    PS2X_PC_SYNC(0x1FAB80u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FAB80u, 0x1FAF70u, 0x1FAF78u)) {
        return;
    }
    PS2X_PC(0x1FAF78u);
label_1faf78:
    // 0x1faf78: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1faf78u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1faf7c: 0x3e00008  jr          $ra
    PS2X_PC(0x1FAF7Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1FAF80u, 0x1FAF7Cu);
        // 0x1faf80: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1FAF7Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1FAF84u);
    // 0x1faf84: 0x0  nop
    PS2X_PC(0x1faf84u);
    // NOP
    PS2X_PC_SYNC(0x1faf88u);
}
