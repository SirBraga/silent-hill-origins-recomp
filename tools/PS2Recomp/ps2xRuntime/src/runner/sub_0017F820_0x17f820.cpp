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

// Function: sub_0017F820
// Address: 0x17f820 - 0x17f840
void sub_0017F820_0x17f820(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0017F820_0x17f820");
#endif

    switch (ctx->pc) {
        case 0x17f834u: goto label_17f834;
        default: break;
    }

    PS2X_PC(0x17f820u);

    // 0x17f820: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x17f820u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x17f824: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x17f824u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x17f828: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x17f828u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x17f82c: 0xc07923e  jal         func_1E48F8
    PS2X_PC(0x17F82Cu);
    SET_GPR_U32(ctx, 31, 0x17F834u);
    PS2X_DELAY_BEGIN(0x17F830u, 0x17F82Cu);
    // 0x17f830: 0xac448998  sw          $a0, -0x7668($v0) (Delay Slot)
    WRITE32(ADD32(GPR_U32(ctx, 2), 4294936984), GPR_U32(ctx, 4));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1E48F8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1E48F8u, 0x17F82Cu, 0x17F834u)) {
        return;
    }
    PS2X_PC(0x17F834u);
label_17f834:
    // 0x17f834: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x17f834u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x17f838: 0x3e00008  jr          $ra
    PS2X_PC(0x17F838u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x17F83Cu, 0x17F838u);
        // 0x17f83c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x17F838u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x17F840u);
}
