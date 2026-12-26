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

// Function: sub_0013E7D0
// Address: 0x13e7d0 - 0x13e818
void sub_0013E7D0_0x13e7d0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0013E7D0_0x13e7d0");
#endif

    switch (ctx->pc) {
        case 0x13e7ecu: goto label_13e7ec;
        case 0x13e7f8u: goto label_13e7f8;
        default: break;
    }

    PS2X_PC(0x13e7d0u);

    // 0x13e7d0: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x13e7d0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x13e7d4: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x13e7d4u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x13e7d8: 0x7fb00010  sq          $s0, 0x10($sp)
    PS2X_PC(0x13e7d8u);
    WRITE128(ADD32(GPR_U32(ctx, 29), 16), GPR_VEC(ctx, 16));
    // 0x13e7dc: 0x80802d  daddu       $s0, $a0, $zero
    PS2X_PC(0x13e7dcu);
    SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x13e7e0: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x13e7e0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x13e7e4: 0xc0808f0  jal         func_2023C0
    PS2X_PC(0x13E7E4u);
    SET_GPR_U32(ctx, 31, 0x13E7ECu);
    PS2X_DELAY_BEGIN(0x13E7E8u, 0x13E7E4u);
    // 0x13e7e8: 0x240401e0  addiu       $a0, $zero, 0x1E0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 480));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2023C0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2023C0u, 0x13E7E4u, 0x13E7ECu)) {
        return;
    }
    PS2X_PC(0x13E7ECu);
label_13e7ec:
    // 0x13e7ec: 0x200282d  daddu       $a1, $s0, $zero
    PS2X_PC(0x13e7ecu);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x13e7f0: 0xc04fa14  jal         func_13E850
    PS2X_PC(0x13E7F0u);
    SET_GPR_U32(ctx, 31, 0x13E7F8u);
    PS2X_DELAY_BEGIN(0x13E7F4u, 0x13E7F0u);
    // 0x13e7f4: 0x40202d  daddu       $a0, $v0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 2) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x13E850u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x13E850u, 0x13E7F0u, 0x13E7F8u)) {
        return;
    }
    PS2X_PC(0x13E7F8u);
label_13e7f8:
    // 0x13e7f8: 0x24430004  addiu       $v1, $v0, 0x4
    PS2X_PC(0x13e7f8u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 2), 4));
    // 0x13e7fc: 0x7bb00010  lq          $s0, 0x10($sp)
    PS2X_PC(0x13e7fcu);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x13e800: 0x2180a  movz        $v1, $zero, $v0
    PS2X_PC(0x13e800u);
    if (GPR_U64(ctx, 2) == 0) SET_GPR_U64(ctx, 3, GPR_U64(ctx, 0));
    // 0x13e804: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x13e804u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x13e808: 0x60102d  daddu       $v0, $v1, $zero
    PS2X_PC(0x13e808u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 3) + (uint64_t)GPR_U64(ctx, 0));
    // 0x13e80c: 0x3e00008  jr          $ra
    PS2X_PC(0x13E80Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x13E810u, 0x13E80Cu);
        // 0x13e810: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x13E80Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x13E814u);
    // 0x13e814: 0x0  nop
    PS2X_PC(0x13e814u);
    // NOP
    PS2X_PC_SYNC(0x13e818u);
}
