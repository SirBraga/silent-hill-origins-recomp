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

// Function: sub_0011CA88
// Address: 0x11ca88 - 0x11caa8
void sub_0011CA88_0x11ca88(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0011CA88_0x11ca88");
#endif

    switch (ctx->pc) {
        case 0x11ca9cu: goto label_11ca9c;
        default: break;
    }

    PS2X_PC(0x11ca88u);

    // 0x11ca88: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x11ca88u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x11ca8c: 0x24040001  addiu       $a0, $zero, 0x1
    PS2X_PC(0x11ca8cu);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x11ca90: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x11ca90u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x11ca94: 0xc0471f6  jal         func_11C7D8
    PS2X_PC(0x11CA94u);
    SET_GPR_U32(ctx, 31, 0x11CA9Cu);
    PS2X_DELAY_BEGIN(0x11CA98u, 0x11CA94u);
    // 0x11ca98: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x11C7D8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x11C7D8u, 0x11CA94u, 0x11CA9Cu)) {
        return;
    }
    PS2X_PC(0x11CA9Cu);
label_11ca9c:
    // 0x11ca9c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x11ca9cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x11caa0: 0x3e00008  jr          $ra
    PS2X_PC(0x11CAA0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x11CAA4u, 0x11CAA0u);
        // 0x11caa4: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x11CAA0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x11CAA8u);
}
