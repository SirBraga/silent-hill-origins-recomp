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

// Function: sub_003229F8
// Address: 0x3229f8 - 0x322a30
void sub_003229F8_0x3229f8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_003229F8_0x3229f8");
#endif

    switch (ctx->pc) {
        case 0x322a10u: goto label_322a10;
        default: break;
    }

    PS2X_PC(0x3229f8u);

    // 0x3229f8: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x3229f8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x3229fc: 0x2402000a  addiu       $v0, $zero, 0xA
    PS2X_PC(0x3229fcu);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 10));
    // 0x322a00: 0x14820007  bne         $a0, $v0, . + 4 + (0x7 << 2)
    PS2X_PC(0x322A00u);
    {
        const bool branch_taken_0x322a00 = (GPR_U64(ctx, 4) != GPR_U64(ctx, 2));
        PS2X_DELAY_BEGIN(0x322A04u, 0x322A00u);
        // 0x322a04: 0xffbf0000  sd          $ra, 0x0($sp) (Delay Slot)
        WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
        PS2X_DELAY_END();
        if (branch_taken_0x322a00) {
            PS2X_PC_SYNC(0x322A20u);
            goto label_322a20;
        }
    }
    PS2X_PC(0x322A08u);
    // 0x322a08: 0xc0c8a44  jal         func_322910
    PS2X_PC(0x322A08u);
    SET_GPR_U32(ctx, 31, 0x322A10u);
    PS2X_DELAY_BEGIN(0x322A0Cu, 0x322A08u);
    // 0x322a0c: 0x2404000d  addiu       $a0, $zero, 0xD (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 13));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x322910u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x322910u, 0x322A08u, 0x322A10u)) {
        return;
    }
    PS2X_PC(0x322A10u);
label_322a10:
    // 0x322a10: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x322a10u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x322a14: 0x2404000a  addiu       $a0, $zero, 0xA
    PS2X_PC(0x322a14u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 10));
    // 0x322a18: 0x80c8a44  j           func_322910
    PS2X_PC(0x322A18u);
    PS2X_DELAY_BEGIN(0x322A1Cu, 0x322A18u);
    // 0x322a1c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x322910u);
    sub_00322910_0x322910(rdram, ctx, runtime); return;
    PS2X_PC(0x322A20u);
label_322a20:
    // 0x322a20: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x322a20u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x322a24: 0x80c8a44  j           func_322910
    PS2X_PC(0x322A24u);
    PS2X_DELAY_BEGIN(0x322A28u, 0x322A24u);
    // 0x322a28: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x322910u);
    sub_00322910_0x322910(rdram, ctx, runtime); return;
    PS2X_PC(0x322A2Cu);
    // 0x322a2c: 0x0  nop
    PS2X_PC(0x322a2cu);
    // NOP
    PS2X_PC_SYNC(0x322a30u);
}
