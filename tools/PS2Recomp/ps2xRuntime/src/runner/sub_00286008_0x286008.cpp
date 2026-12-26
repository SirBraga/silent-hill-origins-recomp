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

// Function: sub_00286008
// Address: 0x286008 - 0x286040
void sub_00286008_0x286008(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00286008_0x286008");
#endif

    switch (ctx->pc) {
        case 0x28602cu: goto label_28602c;
        default: break;
    }

    PS2X_PC(0x286008u);

    // 0x286008: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x286008u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x28600c: 0x3c060028  lui         $a2, 0x28
    PS2X_PC(0x28600cu);
    SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)40 << 16));
    // 0x286010: 0x3c070028  lui         $a3, 0x28
    PS2X_PC(0x286010u);
    SET_GPR_S32(ctx, 7, (int32_t)((uint32_t)40 << 16));
    // 0x286014: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x286014u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x286018: 0x24c656a0  addiu       $a2, $a2, 0x56A0
    PS2X_PC(0x286018u);
    SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 6), 22176));
    // 0x28601c: 0x24e76128  addiu       $a3, $a3, 0x6128
    PS2X_PC(0x28601cu);
    SET_GPR_S32(ctx, 7, (int32_t)ADD32(GPR_U32(ctx, 7), 24872));
    // 0x286020: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x286020u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x286024: 0xc0895e6  jal         func_225798
    PS2X_PC(0x286024u);
    SET_GPR_U32(ctx, 31, 0x28602Cu);
    PS2X_DELAY_BEGIN(0x286028u, 0x286024u);
    // 0x286028: 0x24050102  addiu       $a1, $zero, 0x102 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 258));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x225798u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x225798u, 0x286024u, 0x28602Cu)) {
        return;
    }
    PS2X_PC(0x28602Cu);
label_28602c:
    // 0x28602c: 0x28420000  slti        $v0, $v0, 0x0
    PS2X_PC(0x28602cu);
    SET_GPR_U64(ctx, 2, ((int64_t)GPR_S64(ctx, 2) < (int64_t)(int32_t)0) ? 1 : 0);
    // 0x286030: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x286030u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x286034: 0x38420001  xori        $v0, $v0, 0x1
    PS2X_PC(0x286034u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) ^ (uint64_t)(uint16_t)1);
    // 0x286038: 0x3e00008  jr          $ra
    PS2X_PC(0x286038u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x28603Cu, 0x286038u);
        // 0x28603c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x286038u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x286040u);
}
