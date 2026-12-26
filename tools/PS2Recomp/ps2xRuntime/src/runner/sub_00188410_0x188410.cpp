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

// Function: sub_00188410
// Address: 0x188410 - 0x188438
void sub_00188410_0x188410(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00188410_0x188410");
#endif

    switch (ctx->pc) {
        case 0x18842cu: goto label_18842c;
        default: break;
    }

    PS2X_PC(0x188410u);

    // 0x188410: 0x80282d  daddu       $a1, $a0, $zero
    PS2X_PC(0x188410u);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x188414: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x188414u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x188418: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x188418u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x18841c: 0x8c448ac0  lw          $a0, -0x7540($v0)
    PS2X_PC(0x18841cu);
    SET_GPR_S32(ctx, 4, (int32_t)FAST_READ32(0x338AC0u));
    // 0x188420: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x188420u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x188424: 0xc0622c4  jal         func_188B10
    PS2X_PC(0x188424u);
    SET_GPR_U32(ctx, 31, 0x18842Cu);
    PS2X_PC_SYNC(0x188B10u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x188B10u, 0x188424u, 0x18842Cu)) {
        return;
    }
    PS2X_PC(0x18842Cu);
label_18842c:
    // 0x18842c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x18842cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x188430: 0x3e00008  jr          $ra
    PS2X_PC(0x188430u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x188434u, 0x188430u);
        // 0x188434: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x188430u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x188438u);
}
