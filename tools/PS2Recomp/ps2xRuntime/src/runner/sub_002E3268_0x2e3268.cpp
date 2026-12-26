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

// Function: sub_002E3268
// Address: 0x2e3268 - 0x2e3288
void sub_002E3268_0x2e3268(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002E3268_0x2e3268");
#endif

    PS2X_PC(0x2e3268u);

    // 0x2e3268: 0x80102d  daddu       $v0, $a0, $zero
    PS2X_PC(0x2e3268u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x2e326c: 0xc4c00000  lwc1        $f0, 0x0($a2)
    PS2X_PC(0x2e326cu);
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 6), 0)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[0] = f; }
    // 0x2e3270: 0x8c430088  lw          $v1, 0x88($v0)
    PS2X_PC(0x2e3270u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 2), 136)));
    // 0x2e3274: 0xe4400084  swc1        $f0, 0x84($v0)
    PS2X_PC(0x2e3274u);
    { float f = ctx->f[0]; uint32_t bits; std::memcpy(&bits, &f, sizeof(bits)); WRITE32(ADD32(GPR_U32(ctx, 2), 132), bits); }
    // 0x2e3278: 0x34630040  ori         $v1, $v1, 0x40
    PS2X_PC(0x2e3278u);
    SET_GPR_U64(ctx, 3, GPR_U64(ctx, 3) | (uint64_t)(uint16_t)64);
    // 0x2e327c: 0x3e00008  jr          $ra
    PS2X_PC(0x2E327Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2E3280u, 0x2E327Cu);
        // 0x2e3280: 0xac430088  sw          $v1, 0x88($v0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 2), 136), GPR_U32(ctx, 3));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2E327Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2E3284u);
    // 0x2e3284: 0x0  nop
    PS2X_PC(0x2e3284u);
    // NOP
    PS2X_PC_SYNC(0x2e3288u);
}
