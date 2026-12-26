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

// Function: sub_0024B650
// Address: 0x24b650 - 0x24b670
void sub_0024B650_0x24b650(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0024B650_0x24b650");
#endif

    PS2X_PC(0x24b650u);

    // 0x24b650: 0x8c85000c  lw          $a1, 0xC($a0)
    PS2X_PC(0x24b650u);
    SET_GPR_S32(ctx, 5, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 12)));
    // 0x24b654: 0x3c03fffd  lui         $v1, 0xFFFD
    PS2X_PC(0x24b654u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)65533 << 16));
    // 0x24b658: 0x3463fffc  ori         $v1, $v1, 0xFFFC
    PS2X_PC(0x24b658u);
    SET_GPR_U64(ctx, 3, GPR_U64(ctx, 3) | (uint64_t)(uint16_t)65532);
    // 0x24b65c: 0x80102d  daddu       $v0, $a0, $zero
    PS2X_PC(0x24b65cu);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x24b660: 0xa32824  and         $a1, $a1, $v1
    PS2X_PC(0x24b660u);
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 5) & GPR_U64(ctx, 3));
    // 0x24b664: 0x3e00008  jr          $ra
    PS2X_PC(0x24B664u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x24B668u, 0x24B664u);
        // 0x24b668: 0xac85000c  sw          $a1, 0xC($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 12), GPR_U32(ctx, 5));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x24B664u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x24B66Cu);
    // 0x24b66c: 0x0  nop
    PS2X_PC(0x24b66cu);
    // NOP
    PS2X_PC_SYNC(0x24b670u);
}
