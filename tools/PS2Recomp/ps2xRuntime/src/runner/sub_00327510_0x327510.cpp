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

// Function: sub_00327510
// Address: 0x327510 - 0x327520
void sub_00327510_0x327510(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00327510_0x327510");
#endif

    PS2X_PC(0x327510u);

    // 0x327510: 0x80282d  daddu       $a1, $a0, $zero
    PS2X_PC(0x327510u);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x327514: 0x3c04b000  lui         $a0, 0xB000
    PS2X_PC(0x327514u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)45056 << 16));
    // 0x327518: 0x80c9d20  j           func_327480
    PS2X_PC(0x327518u);
    PS2X_DELAY_BEGIN(0x32751Cu, 0x327518u);
    // 0x32751c: 0x34841020  ori         $a0, $a0, 0x1020 (Delay Slot)
    SET_GPR_U64(ctx, 4, GPR_U64(ctx, 4) | (uint64_t)(uint16_t)4128);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x327480u);
    entry_327480_0x3274f0(rdram, ctx, runtime); return;
    PS2X_PC_SYNC(0x327520u);
}
