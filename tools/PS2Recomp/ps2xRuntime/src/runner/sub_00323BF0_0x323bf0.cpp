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

// Function: sub_00323BF0
// Address: 0x323bf0 - 0x323c10
void sub_00323BF0_0x323bf0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00323BF0_0x323bf0");
#endif

    PS2X_PC(0x323bf0u);

    // 0x323bf0: 0x8c820010  lw          $v0, 0x10($a0)
    PS2X_PC(0x323bf0u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 16)));
    // 0x323bf4: 0x8ca6001c  lw          $a2, 0x1C($a1)
    PS2X_PC(0x323bf4u);
    SET_GPR_S32(ctx, 6, (int32_t)READ32(ADD32(GPR_U32(ctx, 5), 28)));
    // 0x323bf8: 0x8c830014  lw          $v1, 0x14($a0)
    PS2X_PC(0x323bf8u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 20)));
    // 0x323bfc: 0x21080  sll         $v0, $v0, 2
    PS2X_PC(0x323bfcu);
    SET_GPR_S32(ctx, 2, (int32_t)SLL32(GPR_U32(ctx, 2), 2));
    // 0x323c00: 0x461021  addu        $v0, $v0, $a2
    PS2X_PC(0x323c00u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), GPR_U32(ctx, 6)));
    // 0x323c04: 0x3e00008  jr          $ra
    PS2X_PC(0x323C04u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x323C08u, 0x323C04u);
        // 0x323c08: 0xac430000  sw          $v1, 0x0($v0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 2), 0), GPR_U32(ctx, 3));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x323C04u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x323C0Cu);
    // 0x323c0c: 0x0  nop
    PS2X_PC(0x323c0cu);
    // NOP
    PS2X_PC_SYNC(0x323c10u);
}
