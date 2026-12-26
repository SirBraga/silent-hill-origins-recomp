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

// Function: sub_00225788
// Address: 0x225788 - 0x225798
void sub_00225788_0x225788(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00225788_0x225788");
#endif

    PS2X_PC(0x225788u);

    // 0x225788: 0x3c020003  lui         $v0, 0x3
    PS2X_PC(0x225788u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)3 << 16));
    // 0x22578c: 0x3e00008  jr          $ra
    PS2X_PC(0x22578Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x225790u, 0x22578Cu);
        // 0x225790: 0x34427002  ori         $v0, $v0, 0x7002 (Delay Slot)
        SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) | (uint64_t)(uint16_t)28674);
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x22578Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x225794u);
    // 0x225794: 0x0  nop
    PS2X_PC(0x225794u);
    // NOP
    PS2X_PC_SYNC(0x225798u);
}
