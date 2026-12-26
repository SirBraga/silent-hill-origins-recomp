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

// Function: sub_0019D418
// Address: 0x19d418 - 0x19d448
void sub_0019D418_0x19d418(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0019D418_0x19d418");
#endif

    switch (ctx->pc) {
        case 0x19d43cu: goto label_19d43c;
        default: break;
    }

    PS2X_PC(0x19d418u);

    // 0x19d418: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x19d418u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x19d41c: 0x3c02006a  lui         $v0, 0x6A
    PS2X_PC(0x19d41cu);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)106 << 16));
    // 0x19d420: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x19d420u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x19d424: 0x2442ac60  addiu       $v0, $v0, -0x53A0
    PS2X_PC(0x19d424u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 4294945888));
    // 0x19d428: 0x30a50001  andi        $a1, $a1, 0x1
    PS2X_PC(0x19d428u);
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 5) & (uint64_t)(uint16_t)1);
    // 0x19d42c: 0x10a00003  beqz        $a1, . + 4 + (0x3 << 2)
    PS2X_PC(0x19D42Cu);
    {
        const bool branch_taken_0x19d42c = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x19D430u, 0x19D42Cu);
        // 0x19d430: 0xac820010  sw          $v0, 0x10($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 16), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        if (branch_taken_0x19d42c) {
            PS2X_PC_SYNC(0x19D43Cu);
            goto label_19d43c;
        }
    }
    PS2X_PC(0x19D434u);
    // 0x19d434: 0xc0808b8  jal         func_2022E0
    PS2X_PC(0x19D434u);
    SET_GPR_U32(ctx, 31, 0x19D43Cu);
    PS2X_PC_SYNC(0x2022E0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2022E0u, 0x19D434u, 0x19D43Cu)) {
        return;
    }
    PS2X_PC(0x19D43Cu);
label_19d43c:
    // 0x19d43c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x19d43cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x19d440: 0x3e00008  jr          $ra
    PS2X_PC(0x19D440u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x19D444u, 0x19D440u);
        // 0x19d444: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x19D440u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x19D448u);
}
