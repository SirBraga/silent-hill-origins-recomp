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

// Function: sub_001D8158
// Address: 0x1d8158 - 0x1d8188
void sub_001D8158_0x1d8158(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001D8158_0x1d8158");
#endif

    switch (ctx->pc) {
        case 0x1d816cu: goto label_1d816c;
        case 0x1d8174u: goto label_1d8174;
        case 0x1d817cu: goto label_1d817c;
        default: break;
    }

    PS2X_PC(0x1d8158u);

    // 0x1d8158: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1d8158u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1d815c: 0x3c040070  lui         $a0, 0x70
    PS2X_PC(0x1d815cu);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)112 << 16));
    // 0x1d8160: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1d8160u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1d8164: 0xc07fca6  jal         func_1FF298
    PS2X_PC(0x1D8164u);
    SET_GPR_U32(ctx, 31, 0x1D816Cu);
    PS2X_DELAY_BEGIN(0x1D8168u, 0x1D8164u);
    // 0x1d8168: 0x24841a78  addiu       $a0, $a0, 0x1A78 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 6776));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FF298u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FF298u, 0x1D8164u, 0x1D816Cu)) {
        return;
    }
    PS2X_PC(0x1D816Cu);
label_1d816c:
    // 0x1d816c: 0xc081042  jal         func_204108
    PS2X_PC(0x1D816Cu);
    SET_GPR_U32(ctx, 31, 0x1D8174u);
    PS2X_DELAY_BEGIN(0x1D8170u, 0x1D816Cu);
    // 0x1d8170: 0x202d  daddu       $a0, $zero, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x204108u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x204108u, 0x1D816Cu, 0x1D8174u)) {
        return;
    }
    PS2X_PC(0x1D8174u);
label_1d8174:
    // 0x1d8174: 0xc0804a8  jal         func_2012A0
    PS2X_PC(0x1D8174u);
    SET_GPR_U32(ctx, 31, 0x1D817Cu);
    PS2X_PC_SYNC(0x2012A0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2012A0u, 0x1D8174u, 0x1D817Cu)) {
        return;
    }
    PS2X_PC(0x1D817Cu);
label_1d817c:
    // 0x1d817c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1d817cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1d8180: 0x3e00008  jr          $ra
    PS2X_PC(0x1D8180u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1D8184u, 0x1D8180u);
        // 0x1d8184: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1D8180u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1D8188u);
}
