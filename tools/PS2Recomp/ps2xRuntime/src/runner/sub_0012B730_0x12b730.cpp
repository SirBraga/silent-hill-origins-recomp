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

// Function: sub_0012B730
// Address: 0x12b730 - 0x12b748
void sub_0012B730_0x12b730(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0012B730_0x12b730");
#endif

    PS2X_PC(0x12b730u);

    // 0x12b730: 0xc4802d6c  lwc1        $f0, 0x2D6C($a0)
    PS2X_PC(0x12b730u);
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 4), 11628)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[0] = f; }
    // 0x12b734: 0xe4a00000  swc1        $f0, 0x0($a1)
    PS2X_PC(0x12b734u);
    { float f = ctx->f[0]; uint32_t bits; std::memcpy(&bits, &f, sizeof(bits)); WRITE32(ADD32(GPR_U32(ctx, 5), 0), bits); }
    // 0x12b738: 0xc4812d70  lwc1        $f1, 0x2D70($a0)
    PS2X_PC(0x12b738u);
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 4), 11632)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[1] = f; }
    // 0x12b73c: 0x3e00008  jr          $ra
    PS2X_PC(0x12B73Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x12B740u, 0x12B73Cu);
        // 0x12b740: 0xe4c10000  swc1        $f1, 0x0($a2) (Delay Slot)
        { float f = ctx->f[1]; uint32_t bits; std::memcpy(&bits, &f, sizeof(bits)); WRITE32(ADD32(GPR_U32(ctx, 6), 0), bits); }
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x12B73Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x12B744u);
    // 0x12b744: 0x0  nop
    PS2X_PC(0x12b744u);
    // NOP
    PS2X_PC_SYNC(0x12b748u);
}
