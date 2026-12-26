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

// Function: sub_0029A9C0
// Address: 0x29a9c0 - 0x29a9e0
void sub_0029A9C0_0x29a9c0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0029A9C0_0x29a9c0");
#endif

    switch (ctx->pc) {
        case 0x29a9d4u: goto label_29a9d4;
        default: break;
    }

    PS2X_PC(0x29a9c0u);

    // 0x29a9c0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x29a9c0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x29a9c4: 0x52e00  sll         $a1, $a1, 24
    PS2X_PC(0x29a9c4u);
    SET_GPR_S32(ctx, 5, (int32_t)SLL32(GPR_U32(ctx, 5), 24));
    // 0x29a9c8: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x29a9c8u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x29a9cc: 0xc0a6272  jal         func_2989C8
    PS2X_PC(0x29A9CCu);
    SET_GPR_U32(ctx, 31, 0x29A9D4u);
    PS2X_DELAY_BEGIN(0x29A9D0u, 0x29A9CCu);
    // 0x29a9d0: 0x52e03  sra         $a1, $a1, 24 (Delay Slot)
    SET_GPR_S32(ctx, 5, SRA32(GPR_S32(ctx, 5), 24));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2989C8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2989C8u, 0x29A9CCu, 0x29A9D4u)) {
        return;
    }
    PS2X_PC(0x29A9D4u);
label_29a9d4:
    // 0x29a9d4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x29a9d4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x29a9d8: 0x3e00008  jr          $ra
    PS2X_PC(0x29A9D8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x29A9DCu, 0x29A9D8u);
        // 0x29a9dc: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x29A9D8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x29A9E0u);
}
