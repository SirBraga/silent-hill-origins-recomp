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

// Function: sub_001908A0
// Address: 0x1908a0 - 0x1908b0
void sub_001908A0_0x1908a0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001908A0_0x1908a0");
#endif

    switch (ctx->pc) {
        case 0x1908a8u: goto label_1908a8;
        default: break;
    }

    PS2X_PC(0x1908a0u);

    // 0x1908a0: 0xc064314  jal         func_190C50
    PS2X_PC(0x1908A0u);
    SET_GPR_U32(ctx, 31, 0x1908A8u);
    PS2X_DELAY_BEGIN(0x1908A4u, 0x1908A0u);
    // 0x1908a4: 0xe0202d  daddu       $a0, $a3, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 7) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x190C50u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x190C50u, 0x1908A0u, 0x1908A8u)) {
        return;
    }
    PS2X_PC(0x1908A8u);
label_1908a8:
    // 0x1908a8: 0x10000004  b           . + 4 + (0x4 << 2)
    PS2X_PC(0x1908A8u);
    {
        const bool branch_taken_0x1908a8 = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1908ACu, 0x1908A8u);
        // 0x1908ac: 0xdfbf0000  ld          $ra, 0x0($sp) (Delay Slot)
        SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
        PS2X_DELAY_END();
        if (branch_taken_0x1908a8) {
            PS2X_PC_SYNC(0x1908BCu);
            return;
        }
    }
    PS2X_PC_SYNC(0x1908B0u);
}
