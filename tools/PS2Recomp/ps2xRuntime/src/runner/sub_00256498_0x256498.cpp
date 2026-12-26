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

// Function: sub_00256498
// Address: 0x256498 - 0x2564c0
void sub_00256498_0x256498(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00256498_0x256498");
#endif

    switch (ctx->pc) {
        case 0x2564a8u: goto label_2564a8;
        default: break;
    }

    PS2X_PC(0x256498u);

    // 0x256498: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x256498u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x25649c: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x25649cu);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x2564a0: 0xc095894  jal         func_256250
    PS2X_PC(0x2564A0u);
    SET_GPR_U32(ctx, 31, 0x2564A8u);
    PS2X_DELAY_BEGIN(0x2564A4u, 0x2564A0u);
    // 0x2564a4: 0x24050001  addiu       $a1, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x256250u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x256250u, 0x2564A0u, 0x2564A8u)) {
        return;
    }
    PS2X_PC(0x2564A8u);
label_2564a8:
    // 0x2564a8: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x2564a8u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x2564ac: 0x3e00008  jr          $ra
    PS2X_PC(0x2564ACu);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2564B0u, 0x2564ACu);
        // 0x2564b0: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2564ACu, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x2564B4u);
    // 0x2564b4: 0x0  nop
    PS2X_PC(0x2564b4u);
    // NOP
    // 0x2564b8: 0x27bd00b0  addiu       $sp, $sp, 0xB0
    PS2X_PC(0x2564b8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 176));
    // 0x2564bc: 0x0  nop
    PS2X_PC(0x2564bcu);
    // NOP
    PS2X_PC_SYNC(0x2564c0u);
}
