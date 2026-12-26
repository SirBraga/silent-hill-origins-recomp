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

// Function: sub_0017D928
// Address: 0x17d928 - 0x17d970
void sub_0017D928_0x17d928(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_0017D928_0x17d928");
#endif

    switch (ctx->pc) {
        case 0x17d944u: goto label_17d944;
        case 0x17d950u: goto label_17d950;
        default: break;
    }

    PS2X_PC(0x17d928u);

    // 0x17d928: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x17d928u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x17d92c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x17d92cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x17d930: 0x7fb00010  sq          $s0, 0x10($sp)
    PS2X_PC(0x17d930u);
    WRITE128(ADD32(GPR_U32(ctx, 29), 16), GPR_VEC(ctx, 16));
    // 0x17d934: 0x80802d  daddu       $s0, $a0, $zero
    PS2X_PC(0x17d934u);
    SET_GPR_U64(ctx, 16, (uint64_t)GPR_U64(ctx, 4) + (uint64_t)GPR_U64(ctx, 0));
    // 0x17d938: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x17d938u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x17d93c: 0xc0808f0  jal         func_2023C0
    PS2X_PC(0x17D93Cu);
    SET_GPR_U32(ctx, 31, 0x17D944u);
    PS2X_DELAY_BEGIN(0x17D940u, 0x17D93Cu);
    // 0x17d940: 0x2404005c  addiu       $a0, $zero, 0x5C (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 0), 92));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x2023C0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2023C0u, 0x17D93Cu, 0x17D944u)) {
        return;
    }
    PS2X_PC(0x17D944u);
label_17d944:
    // 0x17d944: 0x200282d  daddu       $a1, $s0, $zero
    PS2X_PC(0x17d944u);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x17d948: 0xc05f65c  jal         func_17D970
    PS2X_PC(0x17D948u);
    SET_GPR_U32(ctx, 31, 0x17D950u);
    PS2X_DELAY_BEGIN(0x17D94Cu, 0x17D948u);
    // 0x17d94c: 0x40202d  daddu       $a0, $v0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 2) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x17D970u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x17D970u, 0x17D948u, 0x17D950u)) {
        return;
    }
    PS2X_PC(0x17D950u);
label_17d950:
    // 0x17d950: 0x24430004  addiu       $v1, $v0, 0x4
    PS2X_PC(0x17d950u);
    SET_GPR_S32(ctx, 3, (int32_t)ADD32(GPR_U32(ctx, 2), 4));
    // 0x17d954: 0x7bb00010  lq          $s0, 0x10($sp)
    PS2X_PC(0x17d954u);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x17d958: 0x2180a  movz        $v1, $zero, $v0
    PS2X_PC(0x17d958u);
    if (GPR_U64(ctx, 2) == 0) SET_GPR_U64(ctx, 3, GPR_U64(ctx, 0));
    // 0x17d95c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x17d95cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x17d960: 0x60102d  daddu       $v0, $v1, $zero
    PS2X_PC(0x17d960u);
    SET_GPR_U64(ctx, 2, (uint64_t)GPR_U64(ctx, 3) + (uint64_t)GPR_U64(ctx, 0));
    // 0x17d964: 0x3e00008  jr          $ra
    PS2X_PC(0x17D964u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x17D968u, 0x17D964u);
        // 0x17d968: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x17D964u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x17D96Cu);
    // 0x17d96c: 0x0  nop
    PS2X_PC(0x17d96cu);
    // NOP
    PS2X_PC_SYNC(0x17d970u);
}
