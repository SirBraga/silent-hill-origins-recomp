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

// Function: sub_003061F0
// Address: 0x3061f0 - 0x306230
void sub_003061F0_0x3061f0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_003061F0_0x3061f0");
#endif

    switch (ctx->pc) {
        case 0x306200u: goto label_306200;
        default: break;
    }

    PS2X_PC(0x3061f0u);

    // 0x3061f0: 0x1080000b  beqz        $a0, . + 4 + (0xB << 2)
    PS2X_PC(0x3061F0u);
    {
        const bool branch_taken_0x3061f0 = (GPR_U64(ctx, 4) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x3061F4u, 0x3061F0u);
        // 0x3061f4: 0x42042  srl         $a0, $a0, 1 (Delay Slot)
        SET_GPR_S32(ctx, 4, (int32_t)SRL32(GPR_U32(ctx, 4), 1));
        PS2X_DELAY_END();
        if (branch_taken_0x3061f0) {
            PS2X_PC_SYNC(0x306220u);
            goto label_306220;
        }
    }
    PS2X_PC(0x3061F8u);
    // 0x3061f8: 0x10800007  beqz        $a0, . + 4 + (0x7 << 2)
    PS2X_PC(0x3061F8u);
    {
        const bool branch_taken_0x3061f8 = (GPR_U64(ctx, 4) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x3061FCu, 0x3061F8u);
        // 0x3061fc: 0x102d  daddu       $v0, $zero, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        if (branch_taken_0x3061f8) {
            PS2X_PC_SYNC(0x306218u);
            goto label_306218;
        }
    }
    PS2X_PC(0x306200u);
label_306200:
    // 0x306200: 0x42042  srl         $a0, $a0, 1
    PS2X_PC(0x306200u);
    SET_GPR_S32(ctx, 4, (int32_t)SRL32(GPR_U32(ctx, 4), 1));
    // 0x306204: 0x0  nop
    PS2X_PC(0x306204u);
    // NOP
    // 0x306208: 0x0  nop
    PS2X_PC(0x306208u);
    // NOP
    // 0x30620c: 0x0  nop
    PS2X_PC(0x30620cu);
    // NOP
    // 0x306210: 0x1480fffb  bnez        $a0, . + 4 + (-0x5 << 2)
    PS2X_PC(0x306210u);
    {
        const bool branch_taken_0x306210 = (GPR_U64(ctx, 4) != GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x306214u, 0x306210u);
        // 0x306214: 0x24420001  addiu       $v0, $v0, 0x1 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 1));
        PS2X_DELAY_END();
        if (branch_taken_0x306210) {
            PS2X_PC_SYNC(0x306200u);
            if (PS2X_EE_CHECKPOINT()) {
                return;
            }
            goto label_306200;
        }
    }
    PS2X_PC(0x306218u);
label_306218:
    // 0x306218: 0x3e00008  jr          $ra
    PS2X_PC(0x306218u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x306218u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x306220u);
label_306220:
    // 0x306220: 0x3c02ffff  lui         $v0, 0xFFFF
    PS2X_PC(0x306220u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)65535 << 16));
    // 0x306224: 0x3e00008  jr          $ra
    PS2X_PC(0x306224u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x306228u, 0x306224u);
        // 0x306228: 0x3442ffff  ori         $v0, $v0, 0xFFFF (Delay Slot)
        SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) | (uint64_t)(uint16_t)65535);
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x306224u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x30622Cu);
    // 0x30622c: 0x0  nop
    PS2X_PC(0x30622cu);
    // NOP
    PS2X_PC_SYNC(0x306230u);
}
