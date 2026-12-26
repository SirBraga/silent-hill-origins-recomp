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

// Function: sub_00299D98
// Address: 0x299d98 - 0x299df0
void sub_00299D98_0x299d98(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00299D98_0x299d98");
#endif

    switch (ctx->pc) {
        case 0x299dbcu: goto label_299dbc;
        case 0x299dd8u: goto label_299dd8;
        default: break;
    }

    PS2X_PC(0x299d98u);

    // 0x299d98: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x299d98u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x299d9c: 0x3c030073  lui         $v1, 0x73
    PS2X_PC(0x299d9cu);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)115 << 16));
    // 0x299da0: 0xffb00000  sd          $s0, 0x0($sp)
    PS2X_PC(0x299da0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 16));
    // 0x299da4: 0x8c625e80  lw          $v0, 0x5E80($v1)
    PS2X_PC(0x299da4u);
    SET_GPR_S32(ctx, 2, (int32_t)FAST_READ32(0x735E80u));
    // 0x299da8: 0x24705e80  addiu       $s0, $v1, 0x5E80
    PS2X_PC(0x299da8u);
    SET_GPR_S32(ctx, 16, (int32_t)ADD32(GPR_U32(ctx, 3), 24192));
    // 0x299dac: 0x1440000a  bnez        $v0, . + 4 + (0xA << 2)
    PS2X_PC(0x299DACu);
    {
        const bool branch_taken_0x299dac = (GPR_U64(ctx, 2) != GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x299DB0u, 0x299DACu);
        // 0x299db0: 0xffbf0010  sd          $ra, 0x10($sp) (Delay Slot)
        WRITE64(ADD32(GPR_U32(ctx, 29), 16), GPR_U64(ctx, 31));
        PS2X_DELAY_END();
        if (branch_taken_0x299dac) {
            PS2X_PC_SYNC(0x299DD8u);
            goto label_299dd8;
        }
    }
    PS2X_PC(0x299DB4u);
    // 0x299db4: 0xc0a69d6  jal         func_29A758
    PS2X_PC(0x299DB4u);
    SET_GPR_U32(ctx, 31, 0x299DBCu);
    PS2X_PC_SYNC(0x29A758u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x29A758u, 0x299DB4u, 0x299DBCu)) {
        return;
    }
    PS2X_PC(0x299DBCu);
label_299dbc:
    // 0x299dbc: 0x3c05006b  lui         $a1, 0x6B
    PS2X_PC(0x299dbcu);
    SET_GPR_S32(ctx, 5, (int32_t)((uint32_t)107 << 16));
    // 0x299dc0: 0x3c06006b  lui         $a2, 0x6B
    PS2X_PC(0x299dc0u);
    SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)107 << 16));
    // 0x299dc4: 0x24a5d8b0  addiu       $a1, $a1, -0x2750
    PS2X_PC(0x299dc4u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 5), 4294957232));
    // 0x299dc8: 0x24c6d8d0  addiu       $a2, $a2, -0x2730
    PS2X_PC(0x299dc8u);
    SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 6), 4294957264));
    // 0x299dcc: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x299dccu);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x299dd0: 0xc07eafc  jal         func_1FABF0
    PS2X_PC(0x299DD0u);
    SET_GPR_U32(ctx, 31, 0x299DD8u);
    PS2X_DELAY_BEGIN(0x299DD4u, 0x299DD0u);
    // 0x299dd4: 0x24070001  addiu       $a3, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 7, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FABF0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FABF0u, 0x299DD0u, 0x299DD8u)) {
        return;
    }
    PS2X_PC(0x299DD8u);
label_299dd8:
    // 0x299dd8: 0x200102d  daddu       $v0, $s0, $zero
    PS2X_PC(0x299dd8u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x299ddc: 0xdfbf0010  ld          $ra, 0x10($sp)
    PS2X_PC(0x299ddcu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x299de0: 0xdfb00000  ld          $s0, 0x0($sp)
    PS2X_PC(0x299de0u);
    SET_GPR_U64(ctx, 16, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x299de4: 0x3e00008  jr          $ra
    PS2X_PC(0x299DE4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x299DE8u, 0x299DE4u);
        // 0x299de8: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x299DE4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x299DECu);
    // 0x299dec: 0x0  nop
    PS2X_PC(0x299decu);
    // NOP
    PS2X_PC_SYNC(0x299df0u);
}
