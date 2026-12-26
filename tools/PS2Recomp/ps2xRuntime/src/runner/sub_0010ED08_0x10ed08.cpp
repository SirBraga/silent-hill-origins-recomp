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

// Function: sub_0010ED08
// Address: 0x10ed08 - 0x10ed28
void sub_0010ED08_0x10ed08(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0010ED08_0x10ed08");
#endif

    switch (ctx->pc) {
        case 0x10ed1cu: goto label_10ed1c;
        default: break;
    }

    PS2X_PC(0x10ed08u);

    // 0x10ed08: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x10ed08u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x10ed0c: 0x24040001  addiu       $a0, $zero, 0x1
    PS2X_PC(0x10ed0cu);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x10ed10: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x10ed10u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x10ed14: 0xc043850  jal         func_10E140
    PS2X_PC(0x10ED14u);
    SET_GPR_U32(ctx, 31, 0x10ED1Cu);
    PS2X_DELAY_BEGIN(0x10ED18u, 0x10ED14u);
    // 0x10ed18: 0x3405ffff  ori         $a1, $zero, 0xFFFF (Delay Slot)
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x10E140u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x10E140u, 0x10ED14u, 0x10ED1Cu)) {
        return;
    }
    PS2X_PC(0x10ED1Cu);
label_10ed1c:
    // 0x10ed1c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x10ed1cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x10ed20: 0x3e00008  jr          $ra
    PS2X_PC(0x10ED20u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x10ED24u, 0x10ED20u);
        // 0x10ed24: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x10ED20u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x10ED28u);
}
