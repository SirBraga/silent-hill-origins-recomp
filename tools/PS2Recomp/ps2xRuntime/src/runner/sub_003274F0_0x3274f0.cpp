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

// Function: sub_003274F0
// Address: 0x3274f0 - 0x327500
void sub_003274F0_0x3274f0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_003274F0_0x3274f0");
#endif

    PS2X_PC(0x3274f0u);

    // 0x3274f0: 0x80282d  daddu       $a1, $a0, $zero
    PS2X_PC(0x3274f0u);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x3274f4: 0x3c04b000  lui         $a0, 0xB000
    PS2X_PC(0x3274f4u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)45056 << 16));
    // 0x3274f8: 0x80c9d20  j           func_327480
    PS2X_PC(0x3274F8u);
    PS2X_DELAY_BEGIN(0x3274FCu, 0x3274F8u);
    // 0x3274fc: 0x34841000  ori         $a0, $a0, 0x1000 (Delay Slot)
    SET_GPR_U64(ctx, 4, GPR_U64(ctx, 4) | (uint64_t)(uint16_t)4096);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x327480u);
    entry_327480_0x3274f0(rdram, ctx, runtime); return;
    PS2X_PC_SYNC(0x327500u);
}
