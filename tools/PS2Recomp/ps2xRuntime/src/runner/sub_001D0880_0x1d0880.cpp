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

// Function: sub_001D0880
// Address: 0x1d0880 - 0x1d08d8
void sub_001D0880_0x1d0880(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001D0880_0x1d0880");
#endif

    switch (ctx->pc) {
        case 0x1d08b4u: goto label_1d08b4;
        case 0x1d08c8u: goto label_1d08c8;
        default: break;
    }

    PS2X_PC(0x1d0880u);

    // 0x1d0880: 0x3c02006b  lui         $v0, 0x6B
    PS2X_PC(0x1d0880u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)107 << 16));
    // 0x1d0884: 0x3c040070  lui         $a0, 0x70
    PS2X_PC(0x1d0884u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)112 << 16));
    // 0x1d0888: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x1d0888u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x1d088c: 0x8c4543b8  lw          $a1, 0x43B8($v0)
    PS2X_PC(0x1d088cu);
    SET_GPR_S32(ctx, 5, (int32_t)FAST_READ32(0x6B43B8u));
    // 0x1d0890: 0x8c831a70  lw          $v1, 0x1A70($a0)
    PS2X_PC(0x1d0890u);
    SET_GPR_S32(ctx, 3, (int32_t)FAST_READ32(0x701A70u));
    // 0x1d0894: 0x10a30007  beq         $a1, $v1, . + 4 + (0x7 << 2)
    PS2X_PC(0x1D0894u);
    {
        const bool branch_taken_0x1d0894 = (GPR_U64(ctx, 5) == GPR_U64(ctx, 3));
        PS2X_DELAY_BEGIN(0x1D0898u, 0x1D0894u);
        // 0x1d0898: 0xffbf0010  sd          $ra, 0x10($sp) (Delay Slot)
        WRITE64(ADD32(GPR_U32(ctx, 29), 16), GPR_U64(ctx, 31));
        PS2X_DELAY_END();
        if (branch_taken_0x1d0894) {
            PS2X_PC_SYNC(0x1D08B4u);
            goto label_1d08b4;
        }
    }
    PS2X_PC(0x1D089Cu);
    // 0x1d089c: 0x8ca20000  lw          $v0, 0x0($a1)
    PS2X_PC(0x1d089cu);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 5), 0)));
    // 0x1d08a0: 0x10400004  beqz        $v0, . + 4 + (0x4 << 2)
    PS2X_PC(0x1D08A0u);
    {
        const bool branch_taken_0x1d08a0 = (GPR_U64(ctx, 2) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1D08A4u, 0x1D08A0u);
        // 0x1d08a4: 0x3a0202d  daddu       $a0, $sp, $zero (Delay Slot)
        SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 29) + (uint64_t)GPR_U64(ctx, 0));
        PS2X_DELAY_END();
        if (branch_taken_0x1d08a0) {
            PS2X_PC_SYNC(0x1D08B4u);
            goto label_1d08b4;
        }
    }
    PS2X_PC(0x1D08A8u);
    // 0x1d08a8: 0xafa50000  sw          $a1, 0x0($sp)
    PS2X_PC(0x1d08a8u);
    WRITE32(ADD32(GPR_U32(ctx, 29), 0), GPR_U32(ctx, 5));
    // 0x1d08ac: 0xc07fd18  jal         func_1FF460
    PS2X_PC(0x1D08ACu);
    SET_GPR_U32(ctx, 31, 0x1D08B4u);
    PS2X_DELAY_BEGIN(0x1D08B0u, 0x1D08ACu);
    // 0x1d08b0: 0xafa00004  sw          $zero, 0x4($sp) (Delay Slot)
    WRITE32(ADD32(GPR_U32(ctx, 29), 4), GPR_U32(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FF460u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FF460u, 0x1D08ACu, 0x1D08B4u)) {
        return;
    }
    PS2X_PC(0x1D08B4u);
label_1d08b4:
    // 0x1d08b4: 0x3c020034  lui         $v0, 0x34
    PS2X_PC(0x1d08b4u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)52 << 16));
    // 0x1d08b8: 0x24050001  addiu       $a1, $zero, 0x1
    PS2X_PC(0x1d08b8u);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    // 0x1d08bc: 0x8c449168  lw          $a0, -0x6E98($v0)
    PS2X_PC(0x1d08bcu);
    SET_GPR_S32(ctx, 4, (int32_t)FAST_READ32(0x339168u));
    // 0x1d08c0: 0xc06bede  jal         func_1AFB78
    PS2X_PC(0x1D08C0u);
    SET_GPR_U32(ctx, 31, 0x1D08C8u);
    PS2X_DELAY_BEGIN(0x1D08C4u, 0x1D08C0u);
    // 0x1d08c4: 0x24060001  addiu       $a2, $zero, 0x1 (Delay Slot)
    SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 0), 1));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1AFB78u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1AFB78u, 0x1D08C0u, 0x1D08C8u)) {
        return;
    }
    PS2X_PC(0x1D08C8u);
label_1d08c8:
    // 0x1d08c8: 0xdfbf0010  ld          $ra, 0x10($sp)
    PS2X_PC(0x1d08c8u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x1d08cc: 0x102d  daddu       $v0, $zero, $zero
    PS2X_PC(0x1d08ccu);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 0) + (uint64_t)GPR_U64(ctx, 0));
    // 0x1d08d0: 0x3e00008  jr          $ra
    PS2X_PC(0x1D08D0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1D08D4u, 0x1D08D0u);
        // 0x1d08d4: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1D08D0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1D08D8u);
}
