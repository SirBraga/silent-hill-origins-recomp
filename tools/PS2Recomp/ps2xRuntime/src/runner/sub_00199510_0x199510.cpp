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

// Function: sub_00199510
// Address: 0x199510 - 0x199548
void sub_00199510_0x199510(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00199510_0x199510");
#endif

    switch (ctx->pc) {
        case 0x19953cu: goto label_19953c;
        default: break;
    }

    PS2X_PC(0x199510u);

    // 0x199510: 0x3c030034  lui         $v1, 0x34
    PS2X_PC(0x199510u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)52 << 16));
    // 0x199514: 0xa0202d  daddu       $a0, $a1, $zero
    PS2X_PC(0x199514u);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 5) + (uint64_t)GPR_U64(ctx, 0));
    // 0x199518: 0x8c628bcc  lw          $v0, -0x7434($v1)
    PS2X_PC(0x199518u);
    SET_GPR_S32(ctx, 2, (int32_t)FAST_READ32(0x338BCCu));
    // 0x19951c: 0xc0282d  daddu       $a1, $a2, $zero
    PS2X_PC(0x19951cu);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 6) + (uint64_t)GPR_U64(ctx, 0));
    // 0x199520: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x199520u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x199524: 0xe0302d  daddu       $a2, $a3, $zero
    PS2X_PC(0x199524u);
    SET_GPR_U64(ctx, 6, (uint64_t)GPR_U64(ctx, 7) + (uint64_t)GPR_U64(ctx, 0));
    // 0x199528: 0x24420001  addiu       $v0, $v0, 0x1
    PS2X_PC(0x199528u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 1));
    // 0x19952c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x19952cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x199530: 0x100382d  daddu       $a3, $t0, $zero
    PS2X_PC(0x199530u);
    SET_GPR_U64(ctx, 7, (uint64_t)GPR_U64(ctx, 8) + (uint64_t)GPR_U64(ctx, 0));
    // 0x199534: 0xc0ab178  jal         func_2AC5E0
    PS2X_PC(0x199534u);
    SET_GPR_U32(ctx, 31, 0x19953Cu);
    PS2X_DELAY_BEGIN(0x199538u, 0x199534u);
    // 0x199538: 0xac628bcc  sw          $v0, -0x7434($v1) (Delay Slot)
    WRITE32(ADD32(GPR_U32(ctx, 3), 4294937548), GPR_U32(ctx, 2));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2AC5E0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2AC5E0u, 0x199534u, 0x19953Cu)) {
        return;
    }
    PS2X_PC(0x19953Cu);
label_19953c:
    // 0x19953c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x19953cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x199540: 0x3e00008  jr          $ra
    PS2X_PC(0x199540u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x199544u, 0x199540u);
        // 0x199544: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x199540u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x199548u);
}
