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

// Function: sub_0011F748
// Address: 0x11f748 - 0x11f768
void sub_0011F748_0x11f748(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0011F748_0x11f748");
#endif

    switch (ctx->pc) {
        case 0x11f75cu: goto label_11f75c;
        default: break;
    }

    PS2X_PC(0x11f748u);

    // 0x11f748: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x11f748u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x11f74c: 0x202d  daddu       $a0, $zero, $zero
    PS2X_PC(0x11f74cu);
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x11f750: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x11f750u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x11f754: 0xc047c88  jal         func_11F220
    PS2X_PC(0x11F754u);
    SET_GPR_U32(ctx, 31, 0x11F75Cu);
    PS2X_DELAY_BEGIN(0x11F758u, 0x11F754u);
    // 0x11f758: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x11F220u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x11F220u, 0x11F754u, 0x11F75Cu)) {
        return;
    }
    PS2X_PC(0x11F75Cu);
label_11f75c:
    // 0x11f75c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x11f75cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x11f760: 0x3e00008  jr          $ra
    PS2X_PC(0x11F760u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x11F764u, 0x11F760u);
        // 0x11f764: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x11F760u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x11F768u);
}
