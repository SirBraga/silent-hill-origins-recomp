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

// Function: sub_001DBFF0
// Address: 0x1dbff0 - 0x1dc028
void sub_001DBFF0_0x1dbff0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001DBFF0_0x1dbff0");
#endif

    switch (ctx->pc) {
        case 0x1dc014u: goto label_1dc014;
        default: break;
    }

    PS2X_PC(0x1dbff0u);

    // 0x1dbff0: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x1dbff0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x1dbff4: 0x7fb00010  sq          $s0, 0x10($sp)
    PS2X_PC(0x1dbff4u);
    WRITE128(ADD32(GPR_U32(ctx, 29), 16), GPR_VEC(ctx, 16));
    // 0x1dbff8: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1dbff8u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1dbffc: 0x10a00005  beqz        $a1, . + 4 + (0x5 << 2)
    PS2X_PC(0x1DBFFCu);
    {
        const bool branch_taken_0x1dbffc = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1DC000u, 0x1DBFFCu);
        // 0x1dc000: 0x80802d  daddu       $s0, $a0, $zero (Delay Slot)
        SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        if (branch_taken_0x1dbffc) {
            PS2X_PC_SYNC(0x1DC014u);
            goto label_1dc014;
        }
    }
    PS2X_PC(0x1DC004u);
    // 0x1dc004: 0x12000004  beqz        $s0, . + 4 + (0x4 << 2)
    PS2X_PC(0x1DC004u);
    {
        const bool branch_taken_0x1dc004 = (GPR_U64(ctx, 16) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1DC008u, 0x1DC004u);
        // 0x1dc008: 0x200102d  daddu       $v0, $s0, $zero (Delay Slot)
        SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        if (branch_taken_0x1dc004) {
            PS2X_PC_SYNC(0x1DC018u);
            goto label_1dc018;
        }
    }
    PS2X_PC(0x1DC00Cu);
    // 0x1dc00c: 0xc076fb6  jal         func_1DBED8
    PS2X_PC(0x1DC00Cu);
    SET_GPR_U32(ctx, 31, 0x1DC014u);
    PS2X_DELAY_BEGIN(0x1DC010u, 0x1DC00Cu);
    // 0x1dc010: 0xc4ac0000  lwc1        $f12, 0x0($a1) (Delay Slot)
    { uint32_t bits = READ32(ADD32(GPR_U32(ctx, 5), 0)); float f; std::memcpy(&f, &bits, sizeof(f)); ctx->f[12] = f; }
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1DBED8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1DBED8u, 0x1DC00Cu, 0x1DC014u)) {
        return;
    }
    PS2X_PC(0x1DC014u);
label_1dc014:
    // 0x1dc014: 0x200102d  daddu       $v0, $s0, $zero
    PS2X_PC(0x1dc014u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
label_1dc018:
    // 0x1dc018: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1dc018u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1dc01c: 0x7bb00010  lq          $s0, 0x10($sp)
    PS2X_PC(0x1dc01cu);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x1dc020: 0x3e00008  jr          $ra
    PS2X_PC(0x1DC020u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1DC024u, 0x1DC020u);
        // 0x1dc024: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1DC020u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1DC028u);
}
