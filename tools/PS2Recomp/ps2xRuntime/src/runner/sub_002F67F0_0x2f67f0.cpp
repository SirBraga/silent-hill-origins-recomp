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

// Function: sub_002F67F0
// Address: 0x2f67f0 - 0x2f6830
void sub_002F67F0_0x2f67f0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002F67F0_0x2f67f0");
#endif

    switch (ctx->pc) {
        case 0x2f6824u: goto label_2f6824;
        default: break;
    }

    PS2X_PC(0x2f67f0u);

    // 0x2f67f0: 0x24030184  addiu       $v1, $zero, 0x184
    PS2X_PC(0x2f67f0u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 388));
    // 0x2f67f4: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x2f67f4u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x2f67f8: 0x831818  mult        $v1, $a0, $v1
    PS2X_PC(0x2f67f8u);
    { int64_t result = (int64_t)GPR_S32(ctx, 4) * (int64_t)GPR_S32(ctx, 3); ctx->lo = (uint64_t)(int64_t)(int32_t)result; ctx->hi = (uint64_t)(int64_t)(int32_t)(result >> 32); SET_GPR_S32(ctx, 3, (int32_t)result); }
    // 0x2f67fc: 0x3c020068  lui         $v0, 0x68
    PS2X_PC(0x2f67fcu);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)104 << 16));
    // 0x2f6800: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x2f6800u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2f6804: 0x24426340  addiu       $v0, $v0, 0x6340
    PS2X_PC(0x2f6804u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 25408));
    // 0x2f6808: 0x621821  addu        $v1, $v1, $v0
    PS2X_PC(0x2f6808u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 3), GPR_U32(ctx, 2)));
    // 0x2f680c: 0x9468002a  lhu         $t0, 0x2A($v1)
    PS2X_PC(0x2f680cu);
    SET_GPR_ZE32(ctx, 8, (uint16_t)READ16(ADD32(GPR_U32(ctx, 3), 42)));
    // 0x2f6810: 0x1070018  mult        $zero, $t0, $a3
    PS2X_PC(0x2f6810u);
    { int64_t result = (int64_t)GPR_S32(ctx, 8) * (int64_t)GPR_S32(ctx, 7); ctx->lo = (uint64_t)(int64_t)(int32_t)result; ctx->hi = (uint64_t)(int64_t)(int32_t)(result >> 32); }
    // 0x2f6814: 0x3812  mflo        $a3
    PS2X_PC(0x2f6814u);
    SET_GPR_U64(ctx, 7, ctx->lo);
    // 0x2f6818: 0xc80018  mult        $zero, $a2, $t0
    PS2X_PC(0x2f6818u);
    { int64_t result = (int64_t)GPR_S32(ctx, 6) * (int64_t)GPR_S32(ctx, 8); ctx->lo = (uint64_t)(int64_t)(int32_t)result; ctx->hi = (uint64_t)(int64_t)(int32_t)(result >> 32); }
    // 0x2f681c: 0xc0bdec8  jal         func_2F7B20
    PS2X_PC(0x2F681Cu);
    SET_GPR_U32(ctx, 31, 0x2F6824u);
    PS2X_DELAY_BEGIN(0x2F6820u, 0x2F681Cu);
    // 0x2f6820: 0x3012  mflo        $a2 (Delay Slot)
    SET_GPR_U64(ctx, 6, ctx->lo);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2F7B20u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2F7B20u, 0x2F681Cu, 0x2F6824u)) {
        return;
    }
    PS2X_PC(0x2F6824u);
label_2f6824:
    // 0x2f6824: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2f6824u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2f6828: 0x3e00008  jr          $ra
    PS2X_PC(0x2F6828u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2F682Cu, 0x2F6828u);
        // 0x2f682c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2F6828u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x2F6830u);
}
