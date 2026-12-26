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

// Function: sub_001DA0B8
// Address: 0x1da0b8 - 0x1da0e8
void sub_001DA0B8_0x1da0b8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001DA0B8_0x1da0b8");
#endif

    switch (ctx->pc) {
        case 0x1da0dcu: goto label_1da0dc;
        default: break;
    }

    PS2X_PC(0x1da0b8u);

    // 0x1da0b8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1da0b8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1da0bc: 0x3c02006a  lui         $v0, 0x6A
    PS2X_PC(0x1da0bcu);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)106 << 16));
    // 0x1da0c0: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1da0c0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1da0c4: 0x2442ac60  addiu       $v0, $v0, -0x53A0
    PS2X_PC(0x1da0c4u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 4294945888));
    // 0x1da0c8: 0x30a50001  andi        $a1, $a1, 0x1
    PS2X_PC(0x1da0c8u);
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 5) & (uint64_t)(uint16_t)1);
    // 0x1da0cc: 0x10a00003  beqz        $a1, . + 4 + (0x3 << 2)
    PS2X_PC(0x1DA0CCu);
    {
        const bool branch_taken_0x1da0cc = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1DA0D0u, 0x1DA0CCu);
        // 0x1da0d0: 0xac820010  sw          $v0, 0x10($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 16), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        if (branch_taken_0x1da0cc) {
            PS2X_PC_SYNC(0x1DA0DCu);
            goto label_1da0dc;
        }
    }
    PS2X_PC(0x1DA0D4u);
    // 0x1da0d4: 0xc0808b8  jal         func_2022E0
    PS2X_PC(0x1DA0D4u);
    SET_GPR_U32(ctx, 31, 0x1DA0DCu);
    PS2X_PC_SYNC(0x2022E0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2022E0u, 0x1DA0D4u, 0x1DA0DCu)) {
        return;
    }
    PS2X_PC(0x1DA0DCu);
label_1da0dc:
    // 0x1da0dc: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1da0dcu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1da0e0: 0x3e00008  jr          $ra
    PS2X_PC(0x1DA0E0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1DA0E4u, 0x1DA0E0u);
        // 0x1da0e4: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1DA0E0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1DA0E8u);
}
