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

// Function: sub_0029F438
// Address: 0x29f438 - 0x29f468
void sub_0029F438_0x29f438(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0029F438_0x29f438");
#endif

    switch (ctx->pc) {
        case 0x29f44cu: goto label_29f44c;
        default: break;
    }

    PS2X_PC(0x29f438u);

    // 0x29f438: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x29f438u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x29f43c: 0xffb00000  sd          $s0, 0x0($sp)
    PS2X_PC(0x29f43cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 16));
    // 0x29f440: 0xffbf0010  sd          $ra, 0x10($sp)
    PS2X_PC(0x29f440u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 16), GPR_U64(ctx, 31));
    // 0x29f444: 0xc0a8adc  jal         func_2A2B70
    PS2X_PC(0x29F444u);
    SET_GPR_U32(ctx, 31, 0x29F44Cu);
    PS2X_DELAY_BEGIN(0x29F448u, 0x29F444u);
    // 0x29f448: 0x80802d  daddu       $s0, $a0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2A2B70u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2A2B70u, 0x29F444u, 0x29F44Cu)) {
        return;
    }
    PS2X_PC(0x29F44Cu);
label_29f44c:
    // 0x29f44c: 0x2800b  movn        $s0, $zero, $v0
    PS2X_PC(0x29f44cu);
    if (GPR_U64(ctx, 2) != 0) SET_GPR_U64(ctx, 16, GPR_U64(ctx, 0));
    // 0x29f450: 0xdfbf0010  ld          $ra, 0x10($sp)
    PS2X_PC(0x29f450u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x29f454: 0x200102d  daddu       $v0, $s0, $zero
    PS2X_PC(0x29f454u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x29f458: 0xdfb00000  ld          $s0, 0x0($sp)
    PS2X_PC(0x29f458u);
    SET_GPR_U64(ctx, 16, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x29f45c: 0x3e00008  jr          $ra
    PS2X_PC(0x29F45Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x29F460u, 0x29F45Cu);
        // 0x29f460: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x29F45Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x29F464u);
    // 0x29f464: 0x0  nop
    PS2X_PC(0x29f464u);
    // NOP
    PS2X_PC_SYNC(0x29f468u);
}
