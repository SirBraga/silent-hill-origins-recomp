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

// Function: sub_00152B40
// Address: 0x152b40 - 0x152b60
void sub_00152B40_0x152b40(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00152B40_0x152b40");
#endif

    switch (ctx->pc) {
        case 0x152b54u: goto label_152b54;
        default: break;
    }

    PS2X_PC(0x152b40u);

    // 0x152b40: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x152b40u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x152b44: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x152b44u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x152b48: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x152b48u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x152b4c: 0xc054a4a  jal         func_152928
    PS2X_PC(0x152B4Cu);
    SET_GPR_U32(ctx, 31, 0x152B54u);
    PS2X_DELAY_BEGIN(0x152B50u, 0x152B4Cu);
    // 0x152b50: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x152928u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x152928u, 0x152B4Cu, 0x152B54u)) {
        return;
    }
    PS2X_PC(0x152B54u);
label_152b54:
    // 0x152b54: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x152b54u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x152b58: 0x3e00008  jr          $ra
    PS2X_PC(0x152B58u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x152B5Cu, 0x152B58u);
        // 0x152b5c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x152B58u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x152B60u);
}
