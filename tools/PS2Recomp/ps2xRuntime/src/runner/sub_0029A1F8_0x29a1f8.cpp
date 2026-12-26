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

// Function: sub_0029A1F8
// Address: 0x29a1f8 - 0x29a218
void sub_0029A1F8_0x29a1f8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0029A1F8_0x29a1f8");
#endif

    switch (ctx->pc) {
        case 0x29a208u: goto label_29a208;
        default: break;
    }

    PS2X_PC(0x29a1f8u);

    // 0x29a1f8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x29a1f8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x29a1fc: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x29a1fcu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x29a200: 0xc0a5fe4  jal         func_297F90
    PS2X_PC(0x29A200u);
    SET_GPR_U32(ctx, 31, 0x29A208u);
    PS2X_PC_SYNC(0x297F90u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x297F90u, 0x29A200u, 0x29A208u)) {
        return;
    }
    PS2X_PC(0x29A208u);
label_29a208:
    // 0x29a208: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x29a208u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x29a20c: 0x3e00008  jr          $ra
    PS2X_PC(0x29A20Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x29A210u, 0x29A20Cu);
        // 0x29a210: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x29A20Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x29A214u);
    // 0x29a214: 0x0  nop
    PS2X_PC(0x29a214u);
    // NOP
    PS2X_PC_SYNC(0x29a218u);
}
