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

// Function: sub_001E3F18
// Address: 0x1e3f18 - 0x1e3f50
void sub_001E3F18_0x1e3f18(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001E3F18_0x1e3f18");
#endif

    PS2X_PC(0x1e3f18u);

    // 0x1e3f18: 0xc4a1000c  lwc1        $f1, 0xC($a1)
    PS2X_PC(0x1e3f18u);
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 5), 12)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[1] = f; }
    // 0x1e3f1c: 0xc4c0000c  lwc1        $f0, 0xC($a2)
    PS2X_PC(0x1e3f1cu);
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 6), 12)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[0] = f; }
    // 0x1e3f20: 0x46010001  sub.s       $f0, $f0, $f1
    PS2X_PC(0x1e3f20u);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
    // 0x1e3f24: 0x460c0002  mul.s       $f0, $f0, $f12
    PS2X_PC(0x1e3f24u);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[12]);
    // 0x1e3f28: 0x46010000  add.s       $f0, $f0, $f1
    PS2X_PC(0x1e3f28u);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    // 0x1e3f2c: 0xe480000c  swc1        $f0, 0xC($a0)
    PS2X_PC(0x1e3f2cu);
    { float f = ctx->f[0]; uint32_t bits; std::memcpy(&bits, &f, sizeof(bits)); WRITE32(ADD32(GPR_U32(ctx, 4), 12), bits); }
    // 0x1e3f30: 0xc4a10008  lwc1        $f1, 0x8($a1)
    PS2X_PC(0x1e3f30u);
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 5), 8)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[1] = f; }
    // 0x1e3f34: 0xc4c00008  lwc1        $f0, 0x8($a2)
    PS2X_PC(0x1e3f34u);
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 6), 8)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[0] = f; }
    // 0x1e3f38: 0x46010001  sub.s       $f0, $f0, $f1
    PS2X_PC(0x1e3f38u);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
    // 0x1e3f3c: 0x460c0002  mul.s       $f0, $f0, $f12
    PS2X_PC(0x1e3f3cu);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[12]);
    // 0x1e3f40: 0x46010000  add.s       $f0, $f0, $f1
    PS2X_PC(0x1e3f40u);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    // 0x1e3f44: 0x3e00008  jr          $ra
    PS2X_PC(0x1E3F44u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1E3F48u, 0x1E3F44u);
        // 0x1e3f48: 0xe4800008  swc1        $f0, 0x8($a0) (Delay Slot)
        { float f = ctx->f[0]; uint32_t bits; std::memcpy(&bits, &f, sizeof(bits)); WRITE32(ADD32(GPR_U32(ctx, 4), 8), bits); }
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1E3F44u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x1E3F4Cu);
    // 0x1e3f4c: 0x0  nop
    PS2X_PC(0x1e3f4cu);
    // NOP
    PS2X_PC_SYNC(0x1e3f50u);
}
