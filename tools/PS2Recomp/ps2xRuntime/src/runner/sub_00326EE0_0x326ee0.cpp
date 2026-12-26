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

// Function: sub_00326EE0
// Address: 0x326ee0 - 0x326ef8
void sub_00326EE0_0x326ee0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00326EE0_0x326ee0");
#endif

    PS2X_PC(0x326ee0u);

    // 0x326ee0: 0x40026000  mfc0        $v0, Status
    PS2X_PC(0x326ee0u);
    SET_GPR_S32(ctx, 2, (int32_t)ctx->cop0_status);
    // 0x326ee4: 0x3c030001  lui         $v1, 0x1
    PS2X_PC(0x326ee4u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)1 << 16));
    // 0x326ee8: 0x431024  and         $v0, $v0, $v1
    PS2X_PC(0x326ee8u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) & GPR_U64(ctx, 3));
    // 0x326eec: 0x42000038  ei
    PS2X_PC(0x326eecu);
    ctx->cop0_status |= 0x10000; // Enable interrupts
    // 0x326ef0: 0x3e00008  jr          $ra
    PS2X_PC(0x326EF0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x326EF4u, 0x326EF0u);
        // 0x326ef4: 0x2102b  sltu        $v0, $zero, $v0 (Delay Slot)
        SET_GPR_U64(ctx, 2, ((uint64_t)GPR_U64(ctx, 0) < (uint64_t)GPR_U64(ctx, 2)) ? 1 : 0);
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x326EF0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x326EF8u);
}
