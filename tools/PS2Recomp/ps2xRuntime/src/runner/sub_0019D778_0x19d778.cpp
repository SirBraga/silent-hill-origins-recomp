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

// Function: sub_0019D778
// Address: 0x19d778 - 0x19d7a8
void sub_0019D778_0x19d778(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0019D778_0x19d778");
#endif

    switch (ctx->pc) {
        case 0x19d79cu: goto label_19d79c;
        default: break;
    }

    PS2X_PC(0x19d778u);

    // 0x19d778: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x19d778u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x19d77c: 0x3c02006a  lui         $v0, 0x6A
    PS2X_PC(0x19d77cu);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)106 << 16));
    // 0x19d780: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x19d780u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x19d784: 0x2442ac60  addiu       $v0, $v0, -0x53A0
    PS2X_PC(0x19d784u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 4294945888));
    // 0x19d788: 0x30a50001  andi        $a1, $a1, 0x1
    PS2X_PC(0x19d788u);
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 5) & (uint64_t)(uint16_t)1);
    // 0x19d78c: 0x10a00003  beqz        $a1, . + 4 + (0x3 << 2)
    PS2X_PC(0x19D78Cu);
    {
        const bool branch_taken_0x19d78c = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x19D790u, 0x19D78Cu);
        // 0x19d790: 0xac820010  sw          $v0, 0x10($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 16), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        if (branch_taken_0x19d78c) {
            PS2X_PC_SYNC(0x19D79Cu);
            goto label_19d79c;
        }
    }
    PS2X_PC(0x19D794u);
    // 0x19d794: 0xc0808b8  jal         func_2022E0
    PS2X_PC(0x19D794u);
    SET_GPR_U32(ctx, 31, 0x19D79Cu);
    PS2X_PC_SYNC(0x2022E0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2022E0u, 0x19D794u, 0x19D79Cu)) {
        return;
    }
    PS2X_PC(0x19D79Cu);
label_19d79c:
    // 0x19d79c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x19d79cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x19d7a0: 0x3e00008  jr          $ra
    PS2X_PC(0x19D7A0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x19D7A4u, 0x19D7A0u);
        // 0x19d7a4: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x19D7A0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x19D7A8u);
}
