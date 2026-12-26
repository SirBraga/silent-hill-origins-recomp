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

// Function: sub_001D8968
// Address: 0x1d8968 - 0x1d89a0
void sub_001D8968_0x1d8968(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001D8968_0x1d8968");
#endif

    switch (ctx->pc) {
        case 0x1d897cu: goto label_1d897c;
        case 0x1d898cu: goto label_1d898c;
        default: break;
    }

    PS2X_PC(0x1d8968u);

    // 0x1d8968: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1d8968u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1d896c: 0x282d  daddu       $a1, $zero, $zero
    PS2X_PC(0x1d896cu);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1d8970: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1d8970u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1d8974: 0xc081444  jal         func_205110
    PS2X_PC(0x1D8974u);
    SET_GPR_U32(ctx, 31, 0x1D897Cu);
    PS2X_DELAY_BEGIN(0x1D8978u, 0x1D8974u);
    // 0x1d8978: 0x24060001  addiu       $a2, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x205110u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x205110u, 0x1D8974u, 0x1D897Cu)) {
        return;
    }
    PS2X_PC(0x1D897Cu);
label_1d897c:
    // 0x1d897c: 0x50400005  beql        $v0, $zero, . + 4 + (0x5 << 2)
    PS2X_PC(0x1D897Cu);
    {
        const bool branch_taken_0x1d897c = (GPR_U64(ctx, 2) == GPR_U64(ctx, 0));
        if (branch_taken_0x1d897c) {
            PS2X_DELAY_BEGIN(0x1D8980u, 0x1D897Cu);
            // 0x1d8980: 0x102d  daddu       $v0, $zero, $zero (Delay Slot)
            SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
            PS2X_DELAY_END();
            PS2X_PC_SYNC(0x1D8994u);
            goto label_1d8994;
        }
    }
    PS2X_PC(0x1D8984u);
    // 0x1d8984: 0xc081a96  jal         func_206A58
    PS2X_PC(0x1D8984u);
    SET_GPR_U32(ctx, 31, 0x1D898Cu);
    PS2X_DELAY_BEGIN(0x1D8988u, 0x1D8984u);
    // 0x1d8988: 0x40202d  daddu       $a0, $v0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 2) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x206A58u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x206A58u, 0x1D8984u, 0x1D898Cu)) {
        return;
    }
    PS2X_PC(0x1D898Cu);
label_1d898c:
    // 0x1d898c: 0x10000002  b           . + 4 + (0x2 << 2)
    PS2X_PC(0x1D898Cu);
    {
        const bool branch_taken_0x1d898c = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1D8990u, 0x1D898Cu);
        // 0x1d8990: 0xdfbf0000  ld          $ra, 0x0($sp) (Delay Slot)
        SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
        PS2X_DELAY_END();
        if (branch_taken_0x1d898c) {
            PS2X_PC_SYNC(0x1D8998u);
            goto label_1d8998;
        }
    }
    PS2X_PC(0x1D8994u);
label_1d8994:
    // 0x1d8994: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1d8994u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
label_1d8998:
    // 0x1d8998: 0x3e00008  jr          $ra
    PS2X_PC(0x1D8998u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1D899Cu, 0x1D8998u);
        // 0x1d899c: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1D8998u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1D89A0u);
}
