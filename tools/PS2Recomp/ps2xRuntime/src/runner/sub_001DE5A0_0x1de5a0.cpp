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

// Function: sub_001DE5A0
// Address: 0x1de5a0 - 0x1de5c8
void sub_001DE5A0_0x1de5a0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001DE5A0_0x1de5a0");
#endif

    switch (ctx->pc) {
        case 0x1de5bcu: goto label_1de5bc;
        default: break;
    }

    PS2X_PC(0x1de5a0u);

    // 0x1de5a0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1de5a0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1de5a4: 0x10800005  beqz        $a0, . + 4 + (0x5 << 2)
    PS2X_PC(0x1DE5A4u);
    {
        const bool branch_taken_0x1de5a4 = (GPR_U64(ctx, 4) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1DE5A8u, 0x1DE5A4u);
        // 0x1de5a8: 0xffbf0000  sd          $ra, 0x0($sp) (Delay Slot)
        WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
        PS2X_DELAY_END();
        if (branch_taken_0x1de5a4) {
            PS2X_PC_SYNC(0x1DE5BCu);
            goto label_1de5bc;
        }
    }
    PS2X_PC(0x1DE5ACu);
    // 0x1de5ac: 0x3c05001e  lui         $a1, 0x1E
    PS2X_PC(0x1de5acu);
    SET_GPR_S32(ctx, 5, (int32_t)((uint32_t)30 << 16));
    // 0x1de5b0: 0x302d  daddu       $a2, $zero, $zero
    PS2X_PC(0x1de5b0u);
    SET_GPR_U64(ctx, 6, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1de5b4: 0xc09545a  jal         func_255168
    PS2X_PC(0x1DE5B4u);
    SET_GPR_U32(ctx, 31, 0x1DE5BCu);
    PS2X_DELAY_BEGIN(0x1DE5B8u, 0x1DE5B4u);
    // 0x1de5b8: 0x24a5e6e0  addiu       $a1, $a1, -0x1920 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 5), 4294960864));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x255168u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x255168u, 0x1DE5B4u, 0x1DE5BCu)) {
        return;
    }
    PS2X_PC(0x1DE5BCu);
label_1de5bc:
    // 0x1de5bc: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1de5bcu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1de5c0: 0x3e00008  jr          $ra
    PS2X_PC(0x1DE5C0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1DE5C4u, 0x1DE5C0u);
        // 0x1de5c4: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1DE5C0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1DE5C8u);
}
