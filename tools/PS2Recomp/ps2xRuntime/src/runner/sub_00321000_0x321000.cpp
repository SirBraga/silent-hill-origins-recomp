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

// Function: sub_00321000
// Address: 0x321000 - 0x321010
void sub_00321000_0x321000(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00321000_0x321000");
#endif

    switch (ctx->pc) {
        case 0x321008u: goto label_321008;
        default: break;
    }

    PS2X_PC(0x321000u);

    // 0x321000: 0x24030010  addiu       $v1, $zero, 0x10
    PS2X_PC(0x321000u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 16));
    // 0x321004: 0xc  syscall     0
    PS2X_PC(0x321004u);
    PS2X_PC_SYNC(0x321008u);
runtime->handleSyscall(rdram, ctx, 0x0u);
label_321008:
    // 0x321008: 0x3e00008  jr          $ra
    PS2X_PC(0x321008u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x321008u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x321010u);
}
