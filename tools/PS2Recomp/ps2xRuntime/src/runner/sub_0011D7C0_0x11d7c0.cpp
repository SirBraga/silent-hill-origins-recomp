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

// Function: sub_0011D7C0
// Address: 0x11d7c0 - 0x11d808
void sub_0011D7C0_0x11d7c0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0011D7C0_0x11d7c0");
#endif

    switch (ctx->pc) {
        case 0x11d7dcu: goto label_11d7dc;
        case 0x11d7e8u: goto label_11d7e8;
        default: break;
    }

    PS2X_PC(0x11d7c0u);

    // 0x11d7c0: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x11d7c0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x11d7c4: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x11d7c4u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x11d7c8: 0x7fb00010  sq          $s0, 0x10($sp)
    PS2X_PC(0x11d7c8u);
    WRITE128(ADD32(GPR_U32(ctx, 29), 16), GPR_VEC(ctx, 16));
    // 0x11d7cc: 0x80802d  daddu       $s0, $a0, $zero
    PS2X_PC(0x11d7ccu);
    SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x11d7d0: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x11d7d0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x11d7d4: 0xc0808f0  jal         func_2023C0
    PS2X_PC(0x11D7D4u);
    SET_GPR_U32(ctx, 31, 0x11D7DCu);
    PS2X_DELAY_BEGIN(0x11D7D8u, 0x11D7D4u);
    // 0x11d7d8: 0x24040160  addiu       $a0, $zero, 0x160 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 352));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2023C0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2023C0u, 0x11D7D4u, 0x11D7DCu)) {
        return;
    }
    PS2X_PC(0x11D7DCu);
label_11d7dc:
    // 0x11d7dc: 0x200282d  daddu       $a1, $s0, $zero
    PS2X_PC(0x11d7dcu);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x11d7e0: 0xc047608  jal         func_11D820
    PS2X_PC(0x11D7E0u);
    SET_GPR_U32(ctx, 31, 0x11D7E8u);
    PS2X_DELAY_BEGIN(0x11D7E4u, 0x11D7E0u);
    // 0x11d7e4: 0x40202d  daddu       $a0, $v0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 2) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x11D820u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x11D820u, 0x11D7E0u, 0x11D7E8u)) {
        return;
    }
    PS2X_PC(0x11D7E8u);
label_11d7e8:
    // 0x11d7e8: 0x24430004  addiu       $v1, $v0, 0x4
    PS2X_PC(0x11d7e8u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 2), 4));
    // 0x11d7ec: 0x7bb00010  lq          $s0, 0x10($sp)
    PS2X_PC(0x11d7ecu);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x11d7f0: 0x2180a  movz        $v1, $zero, $v0
    PS2X_PC(0x11d7f0u);
    if (GPR_U64(ctx, 2) == 0) SET_GPR_U64(ctx, 3, GPR_U64(ctx, 0));
    // 0x11d7f4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x11d7f4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x11d7f8: 0x60102d  daddu       $v0, $v1, $zero
    PS2X_PC(0x11d7f8u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 3) + (uint64_t)GPR_U64(ctx, 0));
    // 0x11d7fc: 0x3e00008  jr          $ra
    PS2X_PC(0x11D7FCu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x11D800u, 0x11D7FCu);
        // 0x11d800: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x11D7FCu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x11D804u);
    // 0x11d804: 0x0  nop
    PS2X_PC(0x11d804u);
    // NOP
    PS2X_PC_SYNC(0x11d808u);
}
