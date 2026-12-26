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

// Function: sub_001FAB80
// Address: 0x1fab80 - 0x1fabb0
void sub_001FAB80_0x1fab80(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001FAB80_0x1fab80");
#endif

    switch (ctx->pc) {
        case 0x1faba4u: goto label_1faba4;
        default: break;
    }

    PS2X_PC(0x1fab80u);

    // 0x1fab80: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1fab80u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1fab84: 0x3c02006a  lui         $v0, 0x6A
    PS2X_PC(0x1fab84u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)106 << 16));
    // 0x1fab88: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1fab88u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1fab8c: 0x24422ec8  addiu       $v0, $v0, 0x2EC8
    PS2X_PC(0x1fab8cu);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 11976));
    // 0x1fab90: 0x30a50001  andi        $a1, $a1, 0x1
    PS2X_PC(0x1fab90u);
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 5) & (uint64_t)(uint16_t)1);
    // 0x1fab94: 0x10a00003  beqz        $a1, . + 4 + (0x3 << 2)
    PS2X_PC(0x1FAB94u);
    {
        const bool branch_taken_0x1fab94 = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1FAB98u, 0x1FAB94u);
        // 0x1fab98: 0xac820004  sw          $v0, 0x4($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 4), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        if (branch_taken_0x1fab94) {
            PS2X_PC_SYNC(0x1FABA4u);
            goto label_1faba4;
        }
    }
    PS2X_PC(0x1FAB9Cu);
    // 0x1fab9c: 0xc0808b8  jal         func_2022E0
    PS2X_PC(0x1FAB9Cu);
    SET_GPR_U32(ctx, 31, 0x1FABA4u);
    PS2X_PC_SYNC(0x2022E0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2022E0u, 0x1FAB9Cu, 0x1FABA4u)) {
        return;
    }
    PS2X_PC(0x1FABA4u);
label_1faba4:
    // 0x1faba4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1faba4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1faba8: 0x3e00008  jr          $ra
    PS2X_PC(0x1FABA8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1FABACu, 0x1FABA8u);
        // 0x1fabac: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1FABA8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1FABB0u);
}
