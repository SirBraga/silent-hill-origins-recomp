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

// Function: sub_0020DC50
// Address: 0x20dc50 - 0x20dc68
void sub_0020DC50_0x20dc50(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0020DC50_0x20dc50");
#endif

    PS2X_PC(0x20dc50u);

    // 0x20dc50: 0x8c820000  lw          $v0, 0x0($a0)
    PS2X_PC(0x20dc50u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 0)));
    // 0x20dc54: 0xfc400070  sd          $zero, 0x70($v0)
    PS2X_PC(0x20dc54u);
    WRITE64(ADD32(GPR_U32(ctx, 2), 112), GPR_U64(ctx, 0));
    // 0x20dc58: 0x8c830000  lw          $v1, 0x0($a0)
    PS2X_PC(0x20dc58u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 0)));
    // 0x20dc5c: 0x3e00008  jr          $ra
    PS2X_PC(0x20DC5Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x20DC60u, 0x20DC5Cu);
        // 0x20dc60: 0xac600014  sw          $zero, 0x14($v1) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 3), 20), GPR_U32(ctx, 0));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x20DC5Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x20DC64u);
    // 0x20dc64: 0x0  nop
    PS2X_PC(0x20dc64u);
    // NOP
    PS2X_PC_SYNC(0x20dc68u);
}
