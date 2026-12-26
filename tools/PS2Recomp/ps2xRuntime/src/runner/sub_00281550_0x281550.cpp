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

// Function: sub_00281550
// Address: 0x281550 - 0x281578
void sub_00281550_0x281550(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00281550_0x281550");
#endif

    PS2X_PC(0x281550u);

    // 0x281550: 0x8f828820  lw          $v0, -0x77E0($gp)
    PS2X_PC(0x281550u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 28), 4294936608)));
    // 0x281554: 0xa22821  addu        $a1, $a1, $v0
    PS2X_PC(0x281554u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 5), GPR_U32(ctx, 2)));
    // 0x281558: 0x8ca30000  lw          $v1, 0x0($a1)
    PS2X_PC(0x281558u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 5), 0)));
    // 0x28155c: 0x10600003  beqz        $v1, . + 4 + (0x3 << 2)
    PS2X_PC(0x28155Cu);
    {
        const bool branch_taken_0x28155c = (GPR_U64(ctx, 3) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x281560u, 0x28155Cu);
        // 0x281560: 0x823021  addu        $a2, $a0, $v0 (Delay Slot)
        SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 4), GPR_U32(ctx, 2)));
        PS2X_DELAY_END();
        if (branch_taken_0x28155c) {
            PS2X_PC_SYNC(0x28156Cu);
            goto label_28156c;
        }
    }
    PS2X_PC(0x281564u);
    // 0x281564: 0x24020001  addiu       $v0, $zero, 0x1
    PS2X_PC(0x281564u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x281568: 0xacc20000  sw          $v0, 0x0($a2)
    PS2X_PC(0x281568u);
    WRITE32(ADD32(GPR_U32(ctx, 6), 0), GPR_U32(ctx, 2));
label_28156c:
    // 0x28156c: 0x3e00008  jr          $ra
    PS2X_PC(0x28156Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x281570u, 0x28156Cu);
        // 0x281570: 0x80102d  daddu       $v0, $a0, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x28156Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x281574u);
    // 0x281574: 0x0  nop
    PS2X_PC(0x281574u);
    // NOP
    PS2X_PC_SYNC(0x281578u);
}
