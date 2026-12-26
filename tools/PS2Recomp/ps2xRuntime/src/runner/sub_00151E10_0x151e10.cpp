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

// Function: sub_00151E10
// Address: 0x151e10 - 0x151e18
void sub_00151E10_0x151e10(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00151E10_0x151e10");
#endif

    PS2X_PC(0x151e10u);

    // 0x151e10: 0xc05489e  jal         func_152278
    PS2X_PC(0x151E10u);
    SET_GPR_U32(ctx, 31, 0x151E18u);
    PS2X_DELAY_BEGIN(0x151E14u, 0x151E10u);
    // 0x151e14: 0xc0202d  daddu       $a0, $a2, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 6) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x152278u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x152278u, 0x151E10u, 0x151E18u)) {
        return;
    }
    PS2X_PC_SYNC(0x151E18u);
}
