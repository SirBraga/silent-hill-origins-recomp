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

// Function: sub_001AAA38
// Address: 0x1aaa38 - 0x1aaa70
void sub_001AAA38_0x1aaa38(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001AAA38_0x1aaa38");
#endif

    switch (ctx->pc) {
        case 0x1aaa48u: goto label_1aaa48;
        default: break;
    }

    PS2X_PC(0x1aaa38u);

    // 0x1aaa38: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1aaa38u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1aaa3c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1aaa3cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1aaa40: 0xc06a768  jal         func_1A9DA0
    PS2X_PC(0x1AAA40u);
    SET_GPR_U32(ctx, 31, 0x1AAA48u);
    PS2X_PC_SYNC(0x1A9DA0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1A9DA0u, 0x1AAA40u, 0x1AAA48u)) {
        return;
    }
    PS2X_PC(0x1AAA48u);
label_1aaa48:
    // 0x1aaa48: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1aaa48u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1aaa4c: 0x3e00008  jr          $ra
    PS2X_PC(0x1AAA4Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1AAA50u, 0x1AAA4Cu);
        // 0x1aaa50: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1AAA4Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1AAA54u);
    // 0x1aaa54: 0x0  nop
    PS2X_PC(0x1aaa54u);
    // NOP
    // 0x1aaa58: 0x27bd0040  addiu       $sp, $sp, 0x40
    PS2X_PC(0x1aaa58u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 64));
    // 0x1aaa5c: 0x0  nop
    PS2X_PC(0x1aaa5cu);
    // NOP
    // 0x1aaa60: 0x27bd0020  addiu       $sp, $sp, 0x20
    PS2X_PC(0x1aaa60u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
    // 0x1aaa64: 0x0  nop
    PS2X_PC(0x1aaa64u);
    // NOP
    // 0x1aaa68: 0x27bd0020  addiu       $sp, $sp, 0x20
    PS2X_PC(0x1aaa68u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
    // 0x1aaa6c: 0x0  nop
    PS2X_PC(0x1aaa6cu);
    // NOP
    PS2X_PC_SYNC(0x1aaa70u);
}
