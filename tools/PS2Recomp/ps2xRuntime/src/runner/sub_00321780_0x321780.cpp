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

// Function: sub_00321780
// Address: 0x321780 - 0x321790
void sub_00321780_0x321780(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00321780_0x321780");
#endif

    switch (ctx->pc) {
        case 0x321788u: goto label_321788;
        default: break;
    }

    PS2X_PC(0x321780u);

    // 0x321780: 0x2403007f  addiu       $v1, $zero, 0x7F
    PS2X_PC(0x321780u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 127));
    // 0x321784: 0xc  syscall     0
    PS2X_PC(0x321784u);
    PS2X_PC_SYNC(0x321788u);
runtime->handleSyscall(rdram, ctx, 0x0u);
label_321788:
    // 0x321788: 0x3e00008  jr          $ra
    PS2X_PC(0x321788u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x321788u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x321790u);
}
