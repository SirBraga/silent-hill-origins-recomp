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

// Function: sub_0013A190
// Address: 0x13a190 - 0x13a1c0
void sub_0013A190_0x13a190(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0013A190_0x13a190");
#endif

    switch (ctx->pc) {
        case 0x13a1a4u: goto label_13a1a4;
        default: break;
    }

    PS2X_PC(0x13a190u);

    // 0x13a190: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x13a190u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x13a194: 0x282d  daddu       $a1, $zero, $zero
    PS2X_PC(0x13a194u);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x13a198: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x13a198u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x13a19c: 0xc0c493d  jal         func_3124F4
    PS2X_PC(0x13A19Cu);
    SET_GPR_U32(ctx, 31, 0x13A1A4u);
    PS2X_DELAY_BEGIN(0x13A1A0u, 0x13A19Cu);
    // 0x13a1a0: 0x2406000c  addiu       $a2, $zero, 0xC (Delay Slot)
    SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 0), 12));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x3124F4u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x3124F4u, 0x13A19Cu, 0x13A1A4u)) {
        return;
    }
    PS2X_PC(0x13A1A4u);
label_13a1a4:
    // 0x13a1a4: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x13a1a4u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x13a1a8: 0x3e00008  jr          $ra
    PS2X_PC(0x13A1A8u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x13A1ACu, 0x13A1A8u);
        // 0x13a1ac: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x13A1A8u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x13A1B0u);
    // 0x13a1b0: 0x0  nop
    PS2X_PC(0x13a1b0u);
    // NOP
    // 0x13a1b4: 0x0  nop
    PS2X_PC(0x13a1b4u);
    // NOP
    // 0x13a1b8: 0x27bd0020  addiu       $sp, $sp, 0x20
    PS2X_PC(0x13a1b8u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
    // 0x13a1bc: 0x0  nop
    PS2X_PC(0x13a1bcu);
    // NOP
    PS2X_PC_SYNC(0x13a1c0u);
}
