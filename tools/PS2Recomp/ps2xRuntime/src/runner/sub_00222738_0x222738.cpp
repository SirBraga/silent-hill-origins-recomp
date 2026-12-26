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

// Function: sub_00222738
// Address: 0x222738 - 0x222768
void sub_00222738_0x222738(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00222738_0x222738");
#endif

    switch (ctx->pc) {
        case 0x222754u: goto label_222754;
        default: break;
    }

    PS2X_PC(0x222738u);

    // 0x222738: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x222738u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x22273c: 0x14a00003  bnez        $a1, . + 4 + (0x3 << 2)
    PS2X_PC(0x22273Cu);
    {
        const bool branch_taken_0x22273c = (GPR_U64(ctx, 5) != GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x222740u, 0x22273Cu);
        // 0x222740: 0xffbf0000  sd          $ra, 0x0($sp) (Delay Slot)
        WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
        PS2X_DELAY_END();
        if (branch_taken_0x22273c) {
            PS2X_PC_SYNC(0x22274Cu);
            goto label_22274c;
        }
    }
    PS2X_PC(0x222744u);
    // 0x222744: 0x10000003  b           . + 4 + (0x3 << 2)
    PS2X_PC(0x222744u);
    {
        const bool branch_taken_0x222744 = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x222748u, 0x222744u);
        // 0x222748: 0x102d  daddu       $v0, $zero, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        if (branch_taken_0x222744) {
            PS2X_PC_SYNC(0x222754u);
            goto label_222754;
        }
    }
    PS2X_PC(0x22274Cu);
label_22274c:
    // 0x22274c: 0xc0888ac  jal         func_2222B0
    PS2X_PC(0x22274Cu);
    SET_GPR_U32(ctx, 31, 0x222754u);
    PS2X_PC_SYNC(0x2222B0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2222B0u, 0x22274Cu, 0x222754u)) {
        return;
    }
    PS2X_PC(0x222754u);
label_222754:
    // 0x222754: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x222754u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x222758: 0x3e00008  jr          $ra
    PS2X_PC(0x222758u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x22275Cu, 0x222758u);
        // 0x22275c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x222758u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x222760u);
    // 0x222760: 0x24420000  addiu       $v0, $v0, 0x0
    PS2X_PC(0x222760u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 0));
    // 0x222764: 0x0  nop
    PS2X_PC(0x222764u);
    // NOP
    PS2X_PC_SYNC(0x222768u);
}
