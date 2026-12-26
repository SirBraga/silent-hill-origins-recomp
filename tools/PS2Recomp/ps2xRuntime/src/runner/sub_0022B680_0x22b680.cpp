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

// Function: sub_0022B680
// Address: 0x22b680 - 0x22b6b8
void sub_0022B680_0x22b680(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0022B680_0x22b680");
#endif

    PS2X_PC(0x22b680u);

    // 0x22b680: 0xc4800000  lwc1        $f0, 0x0($a0)
    PS2X_PC(0x22b680u);
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 4), 0)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[0] = f; }
    // 0x22b684: 0xc4810008  lwc1        $f1, 0x8($a0)
    PS2X_PC(0x22b684u);
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 4), 8)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[1] = f; }
    // 0x22b688: 0x3c013f02  lui         $at, 0x3F02
    PS2X_PC(0x22b688u);
    SET_GPR_S32(ctx, 1, (int32_t)((uint32_t)16130 << 16));
    // 0x22b68c: 0x3421660d  ori         $at, $at, 0x660D
    PS2X_PC(0x22b68cu);
    SET_GPR_U64(ctx, 1, GPR_U64(ctx, 1) | (uint64_t)(uint16_t)26125);
    // 0x22b690: 0x44811800  mtc1        $at, $f3
    PS2X_PC(0x22b690u);
    { uint32_t bits = GPR_U32(ctx, 1); std::memcpy(&ctx->f[3], &bits, sizeof(bits)); }
    // 0x22b694: 0x3c013e46  lui         $at, 0x3E46
    PS2X_PC(0x22b694u);
    SET_GPR_S32(ctx, 1, (int32_t)((uint32_t)15942 << 16));
    // 0x22b698: 0x3421de6b  ori         $at, $at, 0xDE6B
    PS2X_PC(0x22b698u);
    SET_GPR_U64(ctx, 1, GPR_U64(ctx, 1) | (uint64_t)(uint16_t)56939);
    // 0x22b69c: 0x44811000  mtc1        $at, $f2
    PS2X_PC(0x22b69cu);
    { uint32_t bits = GPR_U32(ctx, 1); std::memcpy(&ctx->f[2], &bits, sizeof(bits)); }
    // 0x22b6a0: 0x46030003  div.s       $f0, $f0, $f3
    PS2X_PC(0x22b6a0u);
    ctx->f[0] = FPU_DIV_S(ctx, ctx->f[0], ctx->f[3]);
    // 0x22b6a4: 0x46020843  div.s       $f1, $f1, $f2
    PS2X_PC(0x22b6a4u);
    ctx->f[1] = FPU_DIV_S(ctx, ctx->f[1], ctx->f[2]);
    // 0x22b6a8: 0xe4800000  swc1        $f0, 0x0($a0)
    PS2X_PC(0x22b6a8u);
    { float f = ctx->f[0]; uint32_t bits; std::memcpy(&bits, &f, sizeof(bits)); WRITE32(ADD32(GPR_U32(ctx, 4), 0), bits); }
    // 0x22b6ac: 0x3e00008  jr          $ra
    PS2X_PC(0x22B6ACu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x22B6B0u, 0x22B6ACu);
        // 0x22b6b0: 0xe4810008  swc1        $f1, 0x8($a0) (Delay Slot)
        { float f = ctx->f[1]; uint32_t bits; std::memcpy(&bits, &f, sizeof(bits)); WRITE32(ADD32(GPR_U32(ctx, 4), 8), bits); }
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x22B6ACu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x22B6B4u);
    // 0x22b6b4: 0x0  nop
    PS2X_PC(0x22b6b4u);
    // NOP
    PS2X_PC_SYNC(0x22b6b8u);
}
