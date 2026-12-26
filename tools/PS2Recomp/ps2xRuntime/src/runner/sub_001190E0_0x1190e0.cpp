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

// Function: sub_001190E0
// Address: 0x1190e0 - 0x119128
void sub_001190E0_0x1190e0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001190E0_0x1190e0");
#endif

    switch (ctx->pc) {
        case 0x1190fcu: goto label_1190fc;
        case 0x119108u: goto label_119108;
        default: break;
    }

    PS2X_PC(0x1190e0u);

    // 0x1190e0: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x1190e0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x1190e4: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x1190e4u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x1190e8: 0x7fb00010  sq          $s0, 0x10($sp)
    PS2X_PC(0x1190e8u);
    WRITE128(ADD32(GPR_U32(ctx, 29), 16), GPR_VEC(ctx, 16));
    // 0x1190ec: 0x80802d  daddu       $s0, $a0, $zero
    PS2X_PC(0x1190ecu);
    SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1190f0: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1190f0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1190f4: 0xc0808f0  jal         func_2023C0
    PS2X_PC(0x1190F4u);
    SET_GPR_U32(ctx, 31, 0x1190FCu);
    PS2X_DELAY_BEGIN(0x1190F8u, 0x1190F4u);
    // 0x1190f8: 0x240402c0  addiu       $a0, $zero, 0x2C0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 704));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2023C0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2023C0u, 0x1190F4u, 0x1190FCu)) {
        return;
    }
    PS2X_PC(0x1190FCu);
label_1190fc:
    // 0x1190fc: 0x200282d  daddu       $a1, $s0, $zero
    PS2X_PC(0x1190fcu);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x119100: 0xc045384  jal         func_114E10
    PS2X_PC(0x119100u);
    SET_GPR_U32(ctx, 31, 0x119108u);
    PS2X_DELAY_BEGIN(0x119104u, 0x119100u);
    // 0x119104: 0x40202d  daddu       $a0, $v0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 2) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x114E10u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x114E10u, 0x119100u, 0x119108u)) {
        return;
    }
    PS2X_PC(0x119108u);
label_119108:
    // 0x119108: 0x24430004  addiu       $v1, $v0, 0x4
    PS2X_PC(0x119108u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 2), 4));
    // 0x11910c: 0x7bb00010  lq          $s0, 0x10($sp)
    PS2X_PC(0x11910cu);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x119110: 0x2180a  movz        $v1, $zero, $v0
    PS2X_PC(0x119110u);
    if (GPR_U64(ctx, 2) == 0) SET_GPR_U64(ctx, 3, GPR_U64(ctx, 0));
    // 0x119114: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x119114u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x119118: 0x60102d  daddu       $v0, $v1, $zero
    PS2X_PC(0x119118u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 3) + (uint64_t)GPR_U64(ctx, 0));
    // 0x11911c: 0x3e00008  jr          $ra
    PS2X_PC(0x11911Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x119120u, 0x11911Cu);
        // 0x119120: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x11911Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x119124u);
    // 0x119124: 0x0  nop
    PS2X_PC(0x119124u);
    // NOP
    PS2X_PC_SYNC(0x119128u);
}
