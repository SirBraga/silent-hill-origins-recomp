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

// Function: sub_00151E00
// Address: 0x151e00 - 0x151e10
void sub_00151E00_0x151e00(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00151E00_0x151e00");
#endif

    switch (ctx->pc) {
        case 0x151e08u: goto label_151e08;
        default: break;
    }

    PS2X_PC(0x151e00u);

    // 0x151e00: 0xc054884  jal         func_152210
    PS2X_PC(0x151E00u);
    SET_GPR_U32(ctx, 31, 0x151E08u);
    PS2X_DELAY_BEGIN(0x151E04u, 0x151E00u);
    // 0x151e04: 0xc0202d  daddu       $a0, $a2, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 6) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x152210u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x152210u, 0x151E00u, 0x151E08u)) {
        return;
    }
    PS2X_PC(0x151E08u);
label_151e08:
    // 0x151e08: 0x10000004  b           . + 4 + (0x4 << 2)
    PS2X_PC(0x151E08u);
    {
        const bool branch_taken_0x151e08 = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x151E0Cu, 0x151E08u);
        // 0x151e0c: 0xdfbf0000  ld          $ra, 0x0($sp) (Delay Slot)
        SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
        PS2X_DELAY_END();
        if (branch_taken_0x151e08) {
            PS2X_PC_SYNC(0x151E1Cu);
            return;
        }
    }
    PS2X_PC_SYNC(0x151E10u);
}
