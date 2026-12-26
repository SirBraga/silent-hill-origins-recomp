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

// Function: sub_001D7608
// Address: 0x1d7608 - 0x1d7618
void sub_001D7608_0x1d7608(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001D7608_0x1d7608");
#endif

    PS2X_PC(0x1d7608u);

    // 0x1d7608: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x1d7608u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x1d760c: 0x3e00008  jr          $ra
    PS2X_PC(0x1D760Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1D7610u, 0x1D760Cu);
        // 0x1d7610: 0xac449c80  sw          $a0, -0x6380($v0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 2), 4294941824), GPR_U32(ctx, 4));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1D760Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1D7614u);
    // 0x1d7614: 0x0  nop
    PS2X_PC(0x1d7614u);
    // NOP
    PS2X_PC_SYNC(0x1d7618u);
}
