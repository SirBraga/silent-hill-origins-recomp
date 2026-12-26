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

// Function: sub_00175C08
// Address: 0x175c08 - 0x175c50
void sub_00175C08_0x175c08(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00175C08_0x175c08");
#endif

    switch (ctx->pc) {
        case 0x175c24u: goto label_175c24;
        case 0x175c30u: goto label_175c30;
        default: break;
    }

    PS2X_PC(0x175c08u);

    // 0x175c08: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x175c08u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x175c0c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x175c0cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x175c10: 0x7fb00010  sq          $s0, 0x10($sp)
    PS2X_PC(0x175c10u);
    WRITE128(ADD32(GPR_U32(ctx, 29), 16), GPR_VEC(ctx, 16));
    // 0x175c14: 0x80802d  daddu       $s0, $a0, $zero
    PS2X_PC(0x175c14u);
    SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x175c18: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x175c18u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x175c1c: 0xc0808f0  jal         func_2023C0
    PS2X_PC(0x175C1Cu);
    SET_GPR_U32(ctx, 31, 0x175C24u);
    PS2X_DELAY_BEGIN(0x175C20u, 0x175C1Cu);
    // 0x175c20: 0x24040070  addiu       $a0, $zero, 0x70 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 112));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2023C0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2023C0u, 0x175C1Cu, 0x175C24u)) {
        return;
    }
    PS2X_PC(0x175C24u);
label_175c24:
    // 0x175c24: 0x200282d  daddu       $a1, $s0, $zero
    PS2X_PC(0x175c24u);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x175c28: 0xc05d714  jal         func_175C50
    PS2X_PC(0x175C28u);
    SET_GPR_U32(ctx, 31, 0x175C30u);
    PS2X_DELAY_BEGIN(0x175C2Cu, 0x175C28u);
    // 0x175c2c: 0x40202d  daddu       $a0, $v0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 2) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x175C50u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x175C50u, 0x175C28u, 0x175C30u)) {
        return;
    }
    PS2X_PC(0x175C30u);
label_175c30:
    // 0x175c30: 0x24430004  addiu       $v1, $v0, 0x4
    PS2X_PC(0x175c30u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 2), 4));
    // 0x175c34: 0x7bb00010  lq          $s0, 0x10($sp)
    PS2X_PC(0x175c34u);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x175c38: 0x2180a  movz        $v1, $zero, $v0
    PS2X_PC(0x175c38u);
    if (GPR_U64(ctx, 2) == 0) SET_GPR_U64(ctx, 3, GPR_U64(ctx, 0));
    // 0x175c3c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x175c3cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x175c40: 0x60102d  daddu       $v0, $v1, $zero
    PS2X_PC(0x175c40u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 3) + (uint64_t)GPR_U64(ctx, 0));
    // 0x175c44: 0x3e00008  jr          $ra
    PS2X_PC(0x175C44u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x175C48u, 0x175C44u);
        // 0x175c48: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x175C44u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x175C4Cu);
    // 0x175c4c: 0x0  nop
    PS2X_PC(0x175c4cu);
    // NOP
    PS2X_PC_SYNC(0x175c50u);
}
