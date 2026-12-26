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

// Function: sub_00324600
// Address: 0x324600 - 0x324620
void sub_00324600_0x324600(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00324600_0x324600");
#endif

    PS2X_PC(0x324600u);

    // 0x324600: 0x8c830010  lw          $v1, 0x10($a0)
    PS2X_PC(0x324600u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 16)));
    // 0x324604: 0x3c02ffff  lui         $v0, 0xFFFF
    PS2X_PC(0x324604u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)65535 << 16));
    // 0x324608: 0x3442fffe  ori         $v0, $v0, 0xFFFE
    PS2X_PC(0x324608u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) | (uint64_t)(uint16_t)65534);
    // 0x32460c: 0xac800018  sw          $zero, 0x18($a0)
    PS2X_PC(0x32460cu);
    WRITE32(ADD32(GPR_U32(ctx, 4), 24), GPR_U32(ctx, 0));
    // 0x324610: 0x621824  and         $v1, $v1, $v0
    PS2X_PC(0x324610u);
    SET_GPR_U64(ctx, 3, GPR_U64(ctx, 3) & GPR_U64(ctx, 2));
    // 0x324614: 0x3e00008  jr          $ra
    PS2X_PC(0x324614u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x324618u, 0x324614u);
        // 0x324618: 0xac830010  sw          $v1, 0x10($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 16), GPR_U32(ctx, 3));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x324614u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x32461Cu);
    // 0x32461c: 0x0  nop
    PS2X_PC(0x32461cu);
    // NOP
    PS2X_PC_SYNC(0x324620u);
}
