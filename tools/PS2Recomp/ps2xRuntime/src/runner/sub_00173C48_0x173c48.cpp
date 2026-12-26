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

// Function: sub_00173C48
// Address: 0x173c48 - 0x173c98
void sub_00173C48_0x173c48(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00173C48_0x173c48");
#endif

    switch (ctx->pc) {
        case 0x173c78u: goto label_173c78;
        case 0x173c88u: goto label_173c88;
        default: break;
    }

    PS2X_PC(0x173c48u);

    // 0x173c48: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x173c48u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x173c4c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x173c4cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x173c50: 0x8c830044  lw          $v1, 0x44($a0)
    PS2X_PC(0x173c50u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 68)));
    // 0x173c54: 0x8ca20000  lw          $v0, 0x0($a1)
    PS2X_PC(0x173c54u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 5), 0)));
    // 0x173c58: 0x14430009  bne         $v0, $v1, . + 4 + (0x9 << 2)
    PS2X_PC(0x173C58u);
    {
        const bool branch_taken_0x173c58 = (GPR_U64(ctx, 2) != GPR_U64(ctx, 3));
        PS2X_DELAY_BEGIN(0x173C5Cu, 0x173C58u);
        // 0x173c5c: 0x3c020034  lui         $v0, 0x34 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
        PS2X_DELAY_END();
        if (branch_taken_0x173c58) {
            PS2X_PC_SYNC(0x173C80u);
            goto label_173c80;
        }
    }
    PS2X_PC(0x173C60u);
    // 0x173c60: 0x80302d  daddu       $a2, $a0, $zero
    PS2X_PC(0x173c60u);
    SET_GPR_U64(ctx, 6, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x173c64: 0x8c449168  lw          $a0, -0x6E98($v0)
    PS2X_PC(0x173c64u);
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 2), 4294938984)));
    // 0x173c68: 0x24050014  addiu       $a1, $zero, 0x14
    PS2X_PC(0x173c68u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 20));
    // 0x173c6c: 0x24070001  addiu       $a3, $zero, 0x1
    PS2X_PC(0x173c6cu);
    SET_GPR_S32(ctx, 7, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x173c70: 0xc06c24c  jal         func_1B0930
    PS2X_PC(0x173C70u);
    SET_GPR_U32(ctx, 31, 0x173C78u);
    PS2X_DELAY_BEGIN(0x173C74u, 0x173C70u);
    // 0x173c74: 0x24080001  addiu       $t0, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 8, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1B0930u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1B0930u, 0x173C70u, 0x173C78u)) {
        return;
    }
    PS2X_PC(0x173C78u);
label_173c78:
    // 0x173c78: 0x10000004  b           . + 4 + (0x4 << 2)
    PS2X_PC(0x173C78u);
    {
        const bool branch_taken_0x173c78 = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x173C7Cu, 0x173C78u);
        // 0x173c7c: 0xdfbf0000  ld          $ra, 0x0($sp) (Delay Slot)
        SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
        PS2X_DELAY_END();
        if (branch_taken_0x173c78) {
            PS2X_PC_SYNC(0x173C8Cu);
            goto label_173c8c;
        }
    }
    PS2X_PC(0x173C80u);
label_173c80:
    // 0x173c80: 0xc05d852  jal         func_176148
    PS2X_PC(0x173C80u);
    SET_GPR_U32(ctx, 31, 0x173C88u);
    PS2X_PC_SYNC(0x176148u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x176148u, 0x173C80u, 0x173C88u)) {
        return;
    }
    PS2X_PC(0x173C88u);
label_173c88:
    // 0x173c88: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x173c88u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
label_173c8c:
    // 0x173c8c: 0x3e00008  jr          $ra
    PS2X_PC(0x173C8Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x173C90u, 0x173C8Cu);
        // 0x173c90: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x173C8Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x173C94u);
    // 0x173c94: 0x0  nop
    PS2X_PC(0x173c94u);
    // NOP
    PS2X_PC_SYNC(0x173c98u);
}
