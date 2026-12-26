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

// Function: sub_00302A48
// Address: 0x302a48 - 0x302ae0
void sub_00302A48_0x302a48(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00302A48_0x302a48");
#endif

    switch (ctx->pc) {
        case 0x302a60u: goto label_302a60;
        case 0x302a6cu: goto label_302a6c;
        case 0x302a78u: goto label_302a78;
        case 0x302a84u: goto label_302a84;
        case 0x302a90u: goto label_302a90;
        case 0x302a9cu: goto label_302a9c;
        case 0x302aa8u: goto label_302aa8;
        case 0x302ab4u: goto label_302ab4;
        case 0x302ac0u: goto label_302ac0;
        case 0x302accu: goto label_302acc;
        default: break;
    }

    PS2X_PC(0x302a48u);

    // 0x302a48: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x302a48u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x302a4c: 0x24050001  addiu       $a1, $zero, 0x1
    PS2X_PC(0x302a4cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x302a50: 0xffb00000  sd          $s0, 0x0($sp)
    PS2X_PC(0x302a50u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 16));
    // 0x302a54: 0xffbf0010  sd          $ra, 0x10($sp)
    PS2X_PC(0x302a54u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 16), GPR_U64(ctx, 31));
    // 0x302a58: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302A58u);
    SET_GPR_U32(ctx, 31, 0x302A60u);
    PS2X_DELAY_BEGIN(0x302A5Cu, 0x302A58u);
    // 0x302a5c: 0x80802d  daddu       $s0, $a0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302A58u, 0x302A60u)) {
        return;
    }
    PS2X_PC(0x302A60u);
label_302a60:
    // 0x302a60: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x302a60u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x302a64: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302A64u);
    SET_GPR_U32(ctx, 31, 0x302A6Cu);
    PS2X_DELAY_BEGIN(0x302A68u, 0x302A64u);
    // 0x302a68: 0x24050008  addiu       $a1, $zero, 0x8 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 8));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302A64u, 0x302A6Cu)) {
        return;
    }
    PS2X_PC(0x302A6Cu);
label_302a6c:
    // 0x302a6c: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x302a6cu);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x302a70: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302A70u);
    SET_GPR_U32(ctx, 31, 0x302A78u);
    PS2X_DELAY_BEGIN(0x302A74u, 0x302A70u);
    // 0x302a74: 0x24050001  addiu       $a1, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302A70u, 0x302A78u)) {
        return;
    }
    PS2X_PC(0x302A78u);
label_302a78:
    // 0x302a78: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x302a78u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x302a7c: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302A7Cu);
    SET_GPR_U32(ctx, 31, 0x302A84u);
    PS2X_DELAY_BEGIN(0x302A80u, 0x302A7Cu);
    // 0x302a80: 0x24050007  addiu       $a1, $zero, 0x7 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 7));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302A7Cu, 0x302A84u)) {
        return;
    }
    PS2X_PC(0x302A84u);
label_302a84:
    // 0x302a84: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x302a84u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x302a88: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302A88u);
    SET_GPR_U32(ctx, 31, 0x302A90u);
    PS2X_DELAY_BEGIN(0x302A8Cu, 0x302A88u);
    // 0x302a8c: 0x24050001  addiu       $a1, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302A88u, 0x302A90u)) {
        return;
    }
    PS2X_PC(0x302A90u);
label_302a90:
    // 0x302a90: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x302a90u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x302a94: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302A94u);
    SET_GPR_U32(ctx, 31, 0x302A9Cu);
    PS2X_DELAY_BEGIN(0x302A98u, 0x302A94u);
    // 0x302a98: 0x24050014  addiu       $a1, $zero, 0x14 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 20));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302A94u, 0x302A9Cu)) {
        return;
    }
    PS2X_PC(0x302A9Cu);
label_302a9c:
    // 0x302a9c: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x302a9cu);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x302aa0: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302AA0u);
    SET_GPR_U32(ctx, 31, 0x302AA8u);
    PS2X_DELAY_BEGIN(0x302AA4u, 0x302AA0u);
    // 0x302aa4: 0x24050001  addiu       $a1, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302AA0u, 0x302AA8u)) {
        return;
    }
    PS2X_PC(0x302AA8u);
label_302aa8:
    // 0x302aa8: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x302aa8u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x302aac: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302AACu);
    SET_GPR_U32(ctx, 31, 0x302AB4u);
    PS2X_DELAY_BEGIN(0x302AB0u, 0x302AACu);
    // 0x302ab0: 0x24050016  addiu       $a1, $zero, 0x16 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 22));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302AACu, 0x302AB4u)) {
        return;
    }
    PS2X_PC(0x302AB4u);
label_302ab4:
    // 0x302ab4: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x302ab4u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x302ab8: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302AB8u);
    SET_GPR_U32(ctx, 31, 0x302AC0u);
    PS2X_DELAY_BEGIN(0x302ABCu, 0x302AB8u);
    // 0x302abc: 0x24050001  addiu       $a1, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302AB8u, 0x302AC0u)) {
        return;
    }
    PS2X_PC(0x302AC0u);
label_302ac0:
    // 0x302ac0: 0x200202d  daddu       $a0, $s0, $zero
    PS2X_PC(0x302ac0u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x302ac4: 0xc0c0122  jal         func_300488
    PS2X_PC(0x302AC4u);
    SET_GPR_U32(ctx, 31, 0x302ACCu);
    PS2X_DELAY_BEGIN(0x302AC8u, 0x302AC4u);
    // 0x302ac8: 0x24050016  addiu       $a1, $zero, 0x16 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 22));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x300488u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x300488u, 0x302AC4u, 0x302ACCu)) {
        return;
    }
    PS2X_PC(0x302ACCu);
label_302acc:
    // 0x302acc: 0xdfbf0010  ld          $ra, 0x10($sp)
    PS2X_PC(0x302accu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x302ad0: 0xdfb00000  ld          $s0, 0x0($sp)
    PS2X_PC(0x302ad0u);
    SET_GPR_U64(ctx, 16, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x302ad4: 0x3e00008  jr          $ra
    PS2X_PC(0x302AD4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x302AD8u, 0x302AD4u);
        // 0x302ad8: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x302AD4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x302ADCu);
    // 0x302adc: 0x0  nop
    PS2X_PC(0x302adcu);
    // NOP
    PS2X_PC_SYNC(0x302ae0u);
}
