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

// Function: sub_0016BD58
// Address: 0x16bd58 - 0x16bd78
void sub_0016BD58_0x16bd58(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0016BD58_0x16bd58");
#endif

    switch (ctx->pc) {
        case 0x16bd6cu: goto label_16bd6c;
        default: break;
    }

    PS2X_PC(0x16bd58u);

    // 0x16bd58: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x16bd58u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x16bd5c: 0x24040001  addiu       $a0, $zero, 0x1
    PS2X_PC(0x16bd5cu);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x16bd60: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x16bd60u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x16bd64: 0xc05ae40  jal         func_16B900
    PS2X_PC(0x16BD64u);
    SET_GPR_U32(ctx, 31, 0x16BD6Cu);
    PS2X_DELAY_BEGIN(0x16BD68u, 0x16BD64u);
    // 0x16bd68: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x16B900u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x16B900u, 0x16BD64u, 0x16BD6Cu)) {
        return;
    }
    PS2X_PC(0x16BD6Cu);
label_16bd6c:
    // 0x16bd6c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x16bd6cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x16bd70: 0x3e00008  jr          $ra
    PS2X_PC(0x16BD70u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x16BD74u, 0x16BD70u);
        // 0x16bd74: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x16BD70u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x16BD78u);
}
