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

// Function: sub_001ACAA0
// Address: 0x1acaa0 - 0x1acad0
void sub_001ACAA0_0x1acaa0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001ACAA0_0x1acaa0");
#endif

    switch (ctx->pc) {
        case 0x1acac4u: goto label_1acac4;
        default: break;
    }

    PS2X_PC(0x1acaa0u);

    // 0x1acaa0: 0x3c02006a  lui         $v0, 0x6A
    PS2X_PC(0x1acaa0u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)106 << 16));
    // 0x1acaa4: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1acaa4u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1acaa8: 0x2442b820  addiu       $v0, $v0, -0x47E0
    PS2X_PC(0x1acaa8u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 4294948896));
    // 0x1acaac: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1acaacu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1acab0: 0x30a50001  andi        $a1, $a1, 0x1
    PS2X_PC(0x1acab0u);
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 5) & (uint64_t)(uint16_t)1);
    // 0x1acab4: 0x10a00003  beqz        $a1, . + 4 + (0x3 << 2)
    PS2X_PC(0x1ACAB4u);
    {
        const bool branch_taken_0x1acab4 = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1ACAB8u, 0x1ACAB4u);
        // 0x1acab8: 0xac820000  sw          $v0, 0x0($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 0), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        if (branch_taken_0x1acab4) {
            PS2X_PC_SYNC(0x1ACAC4u);
            goto label_1acac4;
        }
    }
    PS2X_PC(0x1ACABCu);
    // 0x1acabc: 0xc0808b8  jal         func_2022E0
    PS2X_PC(0x1ACABCu);
    SET_GPR_U32(ctx, 31, 0x1ACAC4u);
    PS2X_PC_SYNC(0x2022E0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2022E0u, 0x1ACABCu, 0x1ACAC4u)) {
        return;
    }
    PS2X_PC(0x1ACAC4u);
label_1acac4:
    // 0x1acac4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1acac4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1acac8: 0x3e00008  jr          $ra
    PS2X_PC(0x1ACAC8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1ACACCu, 0x1ACAC8u);
        // 0x1acacc: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1ACAC8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1ACAD0u);
}
