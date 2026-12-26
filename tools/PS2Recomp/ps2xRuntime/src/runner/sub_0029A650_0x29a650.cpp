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

// Function: sub_0029A650
// Address: 0x29a650 - 0x29a670
void sub_0029A650_0x29a650(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0029A650_0x29a650");
#endif

    switch (ctx->pc) {
        case 0x29a664u: goto label_29a664;
        default: break;
    }

    PS2X_PC(0x29a650u);

    // 0x29a650: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x29a650u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x29a654: 0x73e00  sll         $a3, $a3, 24
    PS2X_PC(0x29a654u);
    SET_GPR_S32(ctx, 7, (int32_t)SLL32(GPR_U32(ctx, 7), 24));
    // 0x29a658: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x29a658u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x29a65c: 0xc0a6b3c  jal         func_29ACF0
    PS2X_PC(0x29A65Cu);
    SET_GPR_U32(ctx, 31, 0x29A664u);
    PS2X_DELAY_BEGIN(0x29A660u, 0x29A65Cu);
    // 0x29a660: 0x73e03  sra         $a3, $a3, 24 (Delay Slot)
    SET_GPR_S32(ctx, 7, SRA32(GPR_S32(ctx, 7), 24));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x29ACF0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x29ACF0u, 0x29A65Cu, 0x29A664u)) {
        return;
    }
    PS2X_PC(0x29A664u);
label_29a664:
    // 0x29a664: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x29a664u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x29a668: 0x3e00008  jr          $ra
    PS2X_PC(0x29A668u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x29A66Cu, 0x29A668u);
        // 0x29a66c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x29A668u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x29A670u);
}
