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

// Function: sub_002A3D18
// Address: 0x2a3d18 - 0x2a3d30
void sub_002A3D18_0x2a3d18(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_002A3D18_0x2a3d18");
#endif

    PS2X_PC(0x2a3d18u);

    // 0x2a3d18: 0x8c820008  lw          $v0, 0x8($a0)
    PS2X_PC(0x2a3d18u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 8)));
    // 0x2a3d1c: 0x21043  sra         $v0, $v0, 1
    PS2X_PC(0x2a3d1cu);
    SET_GPR_S32(ctx, 2, SRA32(GPR_S32(ctx, 2), 1));
    // 0x2a3d20: 0x38420001  xori        $v0, $v0, 0x1
    PS2X_PC(0x2a3d20u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) ^ (uint64_t)(uint16_t)1);
    // 0x2a3d24: 0x3e00008  jr          $ra
    PS2X_PC(0x2A3D24u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2A3D28u, 0x2A3D24u);
        // 0x2a3d28: 0x30420001  andi        $v0, $v0, 0x1 (Delay Slot)
        SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) & (uint64_t)(uint16_t)1);
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2A3D24u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2A3D2Cu);
    // 0x2a3d2c: 0x0  nop
    PS2X_PC(0x2a3d2cu);
    // NOP
    PS2X_PC_SYNC(0x2a3d30u);
}
