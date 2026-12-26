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

// Function: sub_003285E0
// Address: 0x3285e0 - 0x328628
void sub_003285E0_0x3285e0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_003285E0_0x3285e0");
#endif

    switch (ctx->pc) {
        case 0x3285e8u: goto label_3285e8;
        case 0x3285f0u: goto label_3285f0;
        case 0x328600u: goto label_328600;
        default: break;
    }

    PS2X_PC(0x3285e0u);

    // 0x3285e0: 0x2403005a  addiu       $v1, $zero, 0x5A
    PS2X_PC(0x3285e0u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 0), 90));
    // 0x3285e4: 0xc  syscall     0
    PS2X_PC(0x3285e4u);
    PS2X_PC_SYNC(0x3285E8u);
runtime->handleSyscall(rdram, ctx, 0x0u);
label_3285e8:
    // 0x3285e8: 0x3e00008  jr          $ra
    PS2X_PC(0x3285E8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x3285E8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x3285F0u);
label_3285f0:
    // 0x3285f0: 0x63082  srl         $a2, $a2, 2
    PS2X_PC(0x3285f0u);
    SET_GPR_S32(ctx, 6, (int32_t)SRL32(GPR_U32(ctx, 6), 2));
    // 0x3285f4: 0x10c0000a  beqz        $a2, . + 4 + (0xA << 2)
    PS2X_PC(0x3285F4u);
    {
        const bool branch_taken_0x3285f4 = (GPR_U64(ctx, 6) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x3285F8u, 0x3285F4u);
        // 0x3285f8: 0x382d  daddu       $a3, $zero, $zero (Delay Slot)
        SET_GPR_U64(ctx, 7, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        if (branch_taken_0x3285f4) {
            PS2X_PC_SYNC(0x328620u);
            goto label_328620;
        }
    }
    PS2X_PC(0x3285FCu);
    // 0x3285fc: 0x0  nop
    PS2X_PC(0x3285fcu);
    // NOP
label_328600:
    // 0x328600: 0x8ca30000  lw          $v1, 0x0($a1)
    PS2X_PC(0x328600u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 5), 0)));
    // 0x328604: 0x24e70001  addiu       $a3, $a3, 0x1
    PS2X_PC(0x328604u);
    SET_GPR_S32(ctx, 7, (int32_t)ADD32(GPR_U32(ctx, 7), 1));
    // 0x328608: 0x24a50004  addiu       $a1, $a1, 0x4
    PS2X_PC(0x328608u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 5), 4));
    // 0x32860c: 0xe6102b  sltu        $v0, $a3, $a2
    PS2X_PC(0x32860cu);
    SET_GPR_U64(ctx, 2, ((uint64_t)GPR_U64(ctx, 7) < (uint64_t)GPR_U64(ctx, 6)) ? 1 : 0);
    // 0x328610: 0xac830000  sw          $v1, 0x0($a0)
    PS2X_PC(0x328610u);
    WRITE32(ADD32(GPR_U32(ctx, 4), 0), GPR_U32(ctx, 3));
    // 0x328614: 0x24840004  addiu       $a0, $a0, 0x4
    PS2X_PC(0x328614u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 4));
    // 0x328618: 0x1440fff9  bnez        $v0, . + 4 + (-0x7 << 2)
    PS2X_PC(0x328618u);
    {
        const bool branch_taken_0x328618 = (GPR_U64(ctx, 2) != GPR_U64(ctx, 0));
        if (branch_taken_0x328618) {
            PS2X_PC_SYNC(0x328600u);
            if (PS2X_EE_CHECKPOINT()) {
                return;
            }
            goto label_328600;
        }
    }
    PS2X_PC(0x328620u);
label_328620:
    // 0x328620: 0x3e00008  jr          $ra
    PS2X_PC(0x328620u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x328624u, 0x328620u);
        // 0x328624: 0x102d  daddu       $v0, $zero, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x328620u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x328628u);
}
