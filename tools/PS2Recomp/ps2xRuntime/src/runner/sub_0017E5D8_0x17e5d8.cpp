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

// Function: sub_0017E5D8
// Address: 0x17e5d8 - 0x17e5f0
void sub_0017E5D8_0x17e5d8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0017E5D8_0x17e5d8");
#endif

    PS2X_PC(0x17e5d8u);

    // 0x17e5d8: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x17e5d8u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x17e5dc: 0x42080  sll         $a0, $a0, 2
    PS2X_PC(0x17e5dcu);
    SET_GPR_S32(ctx, 4, (int32_t)SLL32(GPR_U32(ctx, 4), 2));
    // 0x17e5e0: 0x244288b8  addiu       $v0, $v0, -0x7748
    PS2X_PC(0x17e5e0u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 4294936760));
    // 0x17e5e4: 0x822021  addu        $a0, $a0, $v0
    PS2X_PC(0x17e5e4u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), GPR_U32(ctx, 2)));
    // 0x17e5e8: 0x3e00008  jr          $ra
    PS2X_PC(0x17E5E8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x17E5ECu, 0x17E5E8u);
        // 0x17e5ec: 0x8c820000  lw          $v0, 0x0($a0) (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 0)));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x17E5E8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x17E5F0u);
}
