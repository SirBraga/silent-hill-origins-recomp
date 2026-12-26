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

// Function: sub_002250A8
// Address: 0x2250a8 - 0x2250d8
void sub_002250A8_0x2250a8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002250A8_0x2250a8");
#endif

    switch (ctx->pc) {
        case 0x2250c0u: goto label_2250c0;
        default: break;
    }

    PS2X_PC(0x2250a8u);

    // 0x2250a8: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x2250a8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x2250ac: 0x7fb00010  sq          $s0, 0x10($sp)
    PS2X_PC(0x2250acu);
    WRITE128(ADD32(GPR_U32(ctx, 29), 16), GPR_VEC(ctx, 16));
    // 0x2250b0: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2250b0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2250b4: 0x80802d  daddu       $s0, $a0, $zero
    PS2X_PC(0x2250b4u);
    SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x2250b8: 0xc08a16e  jal         func_2285B8
    PS2X_PC(0x2250B8u);
    SET_GPR_U32(ctx, 31, 0x2250C0u);
    PS2X_DELAY_BEGIN(0x2250BCu, 0x2250B8u);
    // 0x2250bc: 0x8e040060  lw          $a0, 0x60($s0) (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 16), 96)));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2285B8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2285B8u, 0x2250B8u, 0x2250C0u)) {
        return;
    }
    PS2X_PC(0x2250C0u);
label_2250c0:
    // 0x2250c0: 0x2800a  movz        $s0, $zero, $v0
    PS2X_PC(0x2250c0u);
    if (GPR_U64(ctx, 2) == 0) SET_GPR_U64(ctx, 16, GPR_U64(ctx, 0));
    // 0x2250c4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2250c4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2250c8: 0x200102d  daddu       $v0, $s0, $zero
    PS2X_PC(0x2250c8u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x2250cc: 0x7bb00010  lq          $s0, 0x10($sp)
    PS2X_PC(0x2250ccu);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x2250d0: 0x3e00008  jr          $ra
    PS2X_PC(0x2250D0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2250D4u, 0x2250D0u);
        // 0x2250d4: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2250D0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x2250D8u);
}
