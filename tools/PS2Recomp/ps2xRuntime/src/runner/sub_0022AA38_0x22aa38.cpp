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

// Function: sub_0022AA38
// Address: 0x22aa38 - 0x22aa58
void sub_0022AA38_0x22aa38(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0022AA38_0x22aa38");
#endif

    PS2X_PC(0x22aa38u);

    // 0x22aa38: 0x3c05006b  lui         $a1, 0x6B
    PS2X_PC(0x22aa38u);
    SET_GPR_S32(ctx, 5, (int32_t)((uint32_t)107 << 16));
    // 0x22aa3c: 0x8ca53ea0  lw          $a1, 0x3EA0($a1)
    PS2X_PC(0x22aa3cu);
    SET_GPR_S32(ctx, 5, (int32_t)FAST_READ32(0x6B3EA0u));
    // 0x22aa40: 0x3c030073  lui         $v1, 0x73
    PS2X_PC(0x22aa40u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)115 << 16));
    // 0x22aa44: 0x24630fc8  addiu       $v1, $v1, 0xFC8
    PS2X_PC(0x22aa44u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 3), 4040));
    // 0x22aa48: 0x24020001  addiu       $v0, $zero, 0x1
    PS2X_PC(0x22aa48u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x22aa4c: 0xa32821  addu        $a1, $a1, $v1
    PS2X_PC(0x22aa4cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 5), GPR_U32(ctx, 3)));
    // 0x22aa50: 0x3e00008  jr          $ra
    PS2X_PC(0x22AA50u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x22AA54u, 0x22AA50u);
        // 0x22aa54: 0xaca4001c  sw          $a0, 0x1C($a1) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 5), 28), GPR_U32(ctx, 4));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x22AA50u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x22AA58u);
}
