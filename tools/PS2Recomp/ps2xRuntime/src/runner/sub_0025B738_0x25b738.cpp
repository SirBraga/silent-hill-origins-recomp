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

// Function: sub_0025B738
// Address: 0x25b738 - 0x25b758
void sub_0025B738_0x25b738(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0025B738_0x25b738");
#endif

    PS2X_PC(0x25b738u);

    // 0x25b738: 0x3c03006b  lui         $v1, 0x6B
    PS2X_PC(0x25b738u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)107 << 16));
    // 0x25b73c: 0x8c633fdc  lw          $v1, 0x3FDC($v1)
    PS2X_PC(0x25b73cu);
    SET_GPR_S32(ctx, 3, (int32_t)FAST_READ32(0x6B3FDCu));
    // 0x25b740: 0x24630001  addiu       $v1, $v1, 0x1
    PS2X_PC(0x25b740u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 3), 1));
    // 0x25b744: 0x3c01006b  lui         $at, 0x6B
    PS2X_PC(0x25b744u);
    SET_GPR_S32(ctx, 1, (int32_t)((uint32_t)107 << 16));
    // 0x25b748: 0xac233fdc  sw          $v1, 0x3FDC($at)
    PS2X_PC(0x25b748u);
    do { uint32_t _value = static_cast<uint32_t>(GPR_U32(ctx, 3)); ps2TraceGuestWrite(rdram, 0x6B3FDCu, 4u, _value, 0u, "WRITE32", ctx); FAST_WRITE32(0x6B3FDCu, _value); } while (0);
    // 0x25b74c: 0x3e00008  jr          $ra
    PS2X_PC(0x25B74Cu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x25B750u, 0x25B74Cu);
        // 0x25b750: 0x80102d  daddu       $v0, $a0, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x25B74Cu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x25B754u);
    // 0x25b754: 0x0  nop
    PS2X_PC(0x25b754u);
    // NOP
    PS2X_PC_SYNC(0x25b758u);
}
