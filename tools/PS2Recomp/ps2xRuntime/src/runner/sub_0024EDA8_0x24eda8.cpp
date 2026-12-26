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

// Function: sub_0024EDA8
// Address: 0x24eda8 - 0x24ee00
void sub_0024EDA8_0x24eda8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0024EDA8_0x24eda8");
#endif

    PS2X_PC(0x24eda8u);

    // 0x24eda8: 0x3c02ffff  lui         $v0, 0xFFFF
    PS2X_PC(0x24eda8u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)65535 << 16));
    // 0x24edac: 0x852821  addu        $a1, $a0, $a1
    PS2X_PC(0x24edacu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 4), GPR_U32(ctx, 5)));
    // 0x24edb0: 0x3442ffe0  ori         $v0, $v0, 0xFFE0
    PS2X_PC(0x24edb0u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) | (uint64_t)(uint16_t)65504);
    // 0x24edb4: 0x24830027  addiu       $v1, $a0, 0x27
    PS2X_PC(0x24edb4u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 4), 39));
    // 0x24edb8: 0xa22824  and         $a1, $a1, $v0
    PS2X_PC(0x24edb8u);
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 5) & GPR_U64(ctx, 2));
    // 0x24edbc: 0x621824  and         $v1, $v1, $v0
    PS2X_PC(0x24edbcu);
    SET_GPR_U64(ctx, 3, GPR_U64(ctx, 3) & GPR_U64(ctx, 2));
    // 0x24edc0: 0xa32823  subu        $a1, $a1, $v1
    PS2X_PC(0x24edc0u);
    SET_GPR_S32(ctx, 5, (int32_t)SUB32(GPR_U32(ctx, 5), GPR_U32(ctx, 3)));
    // 0x24edc4: 0x24a5ffe0  addiu       $a1, $a1, -0x20
    PS2X_PC(0x24edc4u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 5), 4294967264));
    // 0x24edc8: 0x28a20020  slti        $v0, $a1, 0x20
    PS2X_PC(0x24edc8u);
    SET_GPR_U64(ctx, 2, ((int64_t)GPR_S64(ctx, 5) < (int64_t)(int32_t)32) ? 1 : 0);
    // 0x24edcc: 0x14400009  bnez        $v0, . + 4 + (0x9 << 2)
    PS2X_PC(0x24EDCCu);
    {
        const bool branch_taken_0x24edcc = (GPR_U64(ctx, 2) != GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x24EDD0u, 0x24EDCCu);
        // 0x24edd0: 0x24020001  addiu       $v0, $zero, 0x1 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
        PS2X_DELAY_END();
        if (branch_taken_0x24edcc) {
            PS2X_PC_SYNC(0x24EDF4u);
            goto label_24edf4;
        }
    }
    PS2X_PC(0x24EDD4u);
    // 0x24edd4: 0xac65000c  sw          $a1, 0xC($v1)
    PS2X_PC(0x24edd4u);
    WRITE32(ADD32(GPR_U32(ctx, 3), 12), GPR_U32(ctx, 5));
    // 0x24edd8: 0xac640000  sw          $a0, 0x0($v1)
    PS2X_PC(0x24edd8u);
    WRITE32(ADD32(GPR_U32(ctx, 3), 0), GPR_U32(ctx, 4));
    // 0x24eddc: 0xac600004  sw          $zero, 0x4($v1)
    PS2X_PC(0x24eddcu);
    WRITE32(ADD32(GPR_U32(ctx, 3), 4), GPR_U32(ctx, 0));
    // 0x24ede0: 0xac600008  sw          $zero, 0x8($v1)
    PS2X_PC(0x24ede0u);
    WRITE32(ADD32(GPR_U32(ctx, 3), 8), GPR_U32(ctx, 0));
    // 0x24ede4: 0xac600010  sw          $zero, 0x10($v1)
    PS2X_PC(0x24ede4u);
    WRITE32(ADD32(GPR_U32(ctx, 3), 16), GPR_U32(ctx, 0));
    // 0x24ede8: 0xac830004  sw          $v1, 0x4($a0)
    PS2X_PC(0x24ede8u);
    WRITE32(ADD32(GPR_U32(ctx, 4), 4), GPR_U32(ctx, 3));
    // 0x24edec: 0x3e00008  jr          $ra
    PS2X_PC(0x24EDECu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x24EDF0u, 0x24EDECu);
        // 0x24edf0: 0xac830000  sw          $v1, 0x0($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 0), GPR_U32(ctx, 3));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x24EDECu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x24EDF4u);
label_24edf4:
    // 0x24edf4: 0x3e00008  jr          $ra
    PS2X_PC(0x24EDF4u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x24EDF8u, 0x24EDF4u);
        // 0x24edf8: 0x102d  daddu       $v0, $zero, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x24EDF4u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x24EDFCu);
    // 0x24edfc: 0x0  nop
    PS2X_PC(0x24edfcu);
    // NOP
    PS2X_PC_SYNC(0x24ee00u);
}
