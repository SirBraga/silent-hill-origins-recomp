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

// Function: sub_001CA7C8
// Address: 0x1ca7c8 - 0x1ca838
void sub_001CA7C8_0x1ca7c8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001CA7C8_0x1ca7c8");
#endif

    switch (ctx->pc) {
        case 0x1ca7ecu: goto label_1ca7ec;
        case 0x1ca7f4u: goto label_1ca7f4;
        case 0x1ca7fcu: goto label_1ca7fc;
        case 0x1ca804u: goto label_1ca804;
        case 0x1ca80cu: goto label_1ca80c;
        case 0x1ca814u: goto label_1ca814;
        case 0x1ca81cu: goto label_1ca81c;
        case 0x1ca824u: goto label_1ca824;
        default: break;
    }

    PS2X_PC(0x1ca7c8u);

    // 0x1ca7c8: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x1ca7c8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x1ca7cc: 0x3c05006a  lui         $a1, 0x6A
    PS2X_PC(0x1ca7ccu);
    SET_GPR_S32(ctx, 5, (int32_t)((uint32_t)106 << 16));
    // 0x1ca7d0: 0x7fb00010  sq          $s0, 0x10($sp)
    PS2X_PC(0x1ca7d0u);
    WRITE128(ADD32(GPR_U32(ctx, 29), 16), GPR_VEC(ctx, 16));
    // 0x1ca7d4: 0x24a5f948  addiu       $a1, $a1, -0x6B8
    PS2X_PC(0x1ca7d4u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 5), 4294965576));
    // 0x1ca7d8: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1ca7d8u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1ca7dc: 0x80802d  daddu       $s0, $a0, $zero
    PS2X_PC(0x1ca7dcu);
    SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1ca7e0: 0x24060007  addiu       $a2, $zero, 0x7
    PS2X_PC(0x1ca7e0u);
    SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 0), 7));
    // 0x1ca7e4: 0xc08941c  jal         func_225070
    PS2X_PC(0x1CA7E4u);
    SET_GPR_U32(ctx, 31, 0x1CA7ECu);
    PS2X_DELAY_BEGIN(0x1CA7E8u, 0x1CA7E4u);
    // 0x1ca7e8: 0x8e0402b0  lw          $a0, 0x2B0($s0) (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 16), 688)));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x225070u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x225070u, 0x1CA7E4u, 0x1CA7ECu)) {
        return;
    }
    PS2X_PC(0x1CA7ECu);
label_1ca7ec:
    // 0x1ca7ec: 0xc0893a2  jal         func_224E88
    PS2X_PC(0x1CA7ECu);
    SET_GPR_U32(ctx, 31, 0x1CA7F4u);
    PS2X_DELAY_BEGIN(0x1CA7F0u, 0x1CA7ECu);
    // 0x1ca7f0: 0x8e0402b0  lw          $a0, 0x2B0($s0) (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 16), 688)));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x224E88u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x224E88u, 0x1CA7ECu, 0x1CA7F4u)) {
        return;
    }
    PS2X_PC(0x1CA7F4u);
label_1ca7f4:
    // 0x1ca7f4: 0xc072542  jal         func_1C9508
    PS2X_PC(0x1CA7F4u);
    SET_GPR_U32(ctx, 31, 0x1CA7FCu);
    PS2X_DELAY_BEGIN(0x1CA7F8u, 0x1CA7F4u);
    // 0x1ca7f8: 0x200202d  daddu       $a0, $s0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1C9508u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1C9508u, 0x1CA7F4u, 0x1CA7FCu)) {
        return;
    }
    PS2X_PC(0x1CA7FCu);
label_1ca7fc:
    // 0x1ca7fc: 0xc0725d4  jal         func_1C9750
    PS2X_PC(0x1CA7FCu);
    SET_GPR_U32(ctx, 31, 0x1CA804u);
    PS2X_DELAY_BEGIN(0x1CA800u, 0x1CA7FCu);
    // 0x1ca800: 0x200202d  daddu       $a0, $s0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1C9750u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1C9750u, 0x1CA7FCu, 0x1CA804u)) {
        return;
    }
    PS2X_PC(0x1CA804u);
label_1ca804:
    // 0x1ca804: 0xc0773f4  jal         func_1DCFD0
    PS2X_PC(0x1CA804u);
    SET_GPR_U32(ctx, 31, 0x1CA80Cu);
    PS2X_PC_SYNC(0x1DCFD0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1DCFD0u, 0x1CA804u, 0x1CA80Cu)) {
        return;
    }
    PS2X_PC(0x1CA80Cu);
label_1ca80c:
    // 0x1ca80c: 0xc0971bc  jal         func_25C6F0
    PS2X_PC(0x1CA80Cu);
    SET_GPR_U32(ctx, 31, 0x1CA814u);
    PS2X_DELAY_BEGIN(0x1CA810u, 0x1CA80Cu);
    // 0x1ca810: 0x8e0402a0  lw          $a0, 0x2A0($s0) (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 16), 672)));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x25C6F0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x25C6F0u, 0x1CA80Cu, 0x1CA814u)) {
        return;
    }
    PS2X_PC(0x1CA814u);
label_1ca814:
    // 0x1ca814: 0xc0771ba  jal         func_1DC6E8
    PS2X_PC(0x1CA814u);
    SET_GPR_U32(ctx, 31, 0x1CA81Cu);
    PS2X_DELAY_BEGIN(0x1CA818u, 0x1CA814u);
    // 0x1ca818: 0x24040001  addiu       $a0, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1DC6E8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1DC6E8u, 0x1CA814u, 0x1CA81Cu)) {
        return;
    }
    PS2X_PC(0x1CA81Cu);
label_1ca81c:
    // 0x1ca81c: 0xc08939a  jal         func_224E68
    PS2X_PC(0x1CA81Cu);
    SET_GPR_U32(ctx, 31, 0x1CA824u);
    PS2X_DELAY_BEGIN(0x1CA820u, 0x1CA81Cu);
    // 0x1ca820: 0x8e0402b0  lw          $a0, 0x2B0($s0) (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 16), 688)));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x224E68u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x224E68u, 0x1CA81Cu, 0x1CA824u)) {
        return;
    }
    PS2X_PC(0x1CA824u);
label_1ca824:
    // 0x1ca824: 0x7bb00010  lq          $s0, 0x10($sp)
    PS2X_PC(0x1ca824u);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x1ca828: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1ca828u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1ca82c: 0x3e00008  jr          $ra
    PS2X_PC(0x1CA82Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1CA830u, 0x1CA82Cu);
        // 0x1ca830: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1CA82Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1CA834u);
    // 0x1ca834: 0x0  nop
    PS2X_PC(0x1ca834u);
    // NOP
    PS2X_PC_SYNC(0x1ca838u);
}
