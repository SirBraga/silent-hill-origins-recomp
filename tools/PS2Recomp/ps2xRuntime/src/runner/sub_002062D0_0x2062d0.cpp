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

// Function: sub_002062D0
// Address: 0x2062d0 - 0x2062f8
void sub_002062D0_0x2062d0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002062D0_0x2062d0");
#endif

    switch (ctx->pc) {
        case 0x2062ecu: goto label_2062ec;
        default: break;
    }

    PS2X_PC(0x2062d0u);

    // 0x2062d0: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2062d0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2062d4: 0x3c02006a  lui         $v0, 0x6A
    PS2X_PC(0x2062d4u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)106 << 16));
    // 0x2062d8: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2062d8u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2062dc: 0x80182d  daddu       $v1, $a0, $zero
    PS2X_PC(0x2062dcu);
    SET_GPR_U64(ctx, 3, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x2062e0: 0x24423f18  addiu       $v0, $v0, 0x3F18
    PS2X_PC(0x2062e0u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 16152));
    // 0x2062e4: 0xc0815d0  jal         func_205740
    PS2X_PC(0x2062E4u);
    SET_GPR_U32(ctx, 31, 0x2062ECu);
    PS2X_DELAY_BEGIN(0x2062E8u, 0x2062E4u);
    // 0x2062e8: 0xac620028  sw          $v0, 0x28($v1) (Delay Slot)
    WRITE32(ADD32(GPR_U32(ctx, 3), 40), GPR_U32(ctx, 2));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x205740u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x205740u, 0x2062E4u, 0x2062ECu)) {
        return;
    }
    PS2X_PC(0x2062ECu);
label_2062ec:
    // 0x2062ec: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2062ecu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2062f0: 0x3e00008  jr          $ra
    PS2X_PC(0x2062F0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2062F4u, 0x2062F0u);
        // 0x2062f4: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2062F0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x2062F8u);
}
