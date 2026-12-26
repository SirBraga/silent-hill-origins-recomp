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

// Function: sub_00328628
// Address: 0x328628 - 0x328638
void sub_00328628_0x328628(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00328628_0x328628");
#endif

    switch (ctx->pc) {
        case 0x328630u: goto label_328630;
        default: break;
    }

    PS2X_PC(0x328628u);

    // 0x328628: 0x2403005b  addiu       $v1, $zero, 0x5B
    PS2X_PC(0x328628u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 91));
    // 0x32862c: 0xc  syscall     0
    PS2X_PC(0x32862cu);
    PS2X_PC_SYNC(0x328630u);
runtime->handleSyscall(rdram, ctx, 0x0u);
label_328630:
    // 0x328630: 0x3e00008  jr          $ra
    PS2X_PC(0x328630u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x328630u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x328638u);
}
