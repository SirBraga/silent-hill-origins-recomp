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

// Function: sub_001FB138
// Address: 0x1fb138 - 0x1fb168
void sub_001FB138_0x1fb138(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001FB138_0x1fb138");
#endif

    switch (ctx->pc) {
        case 0x1fb15cu: goto label_1fb15c;
        default: break;
    }

    PS2X_PC(0x1fb138u);

    // 0x1fb138: 0x3c02006a  lui         $v0, 0x6A
    PS2X_PC(0x1fb138u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)106 << 16));
    // 0x1fb13c: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x1fb13cu);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
    // 0x1fb140: 0x24422cf8  addiu       $v0, $v0, 0x2CF8
    PS2X_PC(0x1fb140u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 2), 11512));
    // 0x1fb144: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC(0x1fb144u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
    // 0x1fb148: 0x30a50001  andi        $a1, $a1, 0x1
    PS2X_PC(0x1fb148u);
    SET_GPR_U64(ctx, 5, GPR_U64(ctx, 5) & (uint64_t)(uint16_t)1);
    // 0x1fb14c: 0x10a00003  beqz        $a1, . + 4 + (0x3 << 2)
    PS2X_PC(0x1FB14Cu);
    {
        const bool branch_taken_0x1fb14c = (GPR_U64(ctx, 5) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x1FB150u, 0x1FB14Cu);
        // 0x1fb150: 0xac820000  sw          $v0, 0x0($a0) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 4), 0), GPR_U32(ctx, 2));
        PS2X_DELAY_END();
        if (branch_taken_0x1fb14c) {
            PS2X_PC_SYNC(0x1FB15Cu);
            goto label_1fb15c;
        }
    }
    PS2X_PC(0x1FB154u);
    // 0x1fb154: 0xc0808b8  jal         func_2022E0
    PS2X_PC(0x1FB154u);
    SET_GPR_U32(ctx, 31, 0x1FB15Cu);
    PS2X_PC_SYNC(0x2022E0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x2022E0u, 0x1FB154u, 0x1FB15Cu)) {
        return;
    }
    PS2X_PC(0x1FB15Cu);
label_1fb15c:
    // 0x1fb15c: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x1fb15cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x1fb160: 0x3e00008  jr          $ra
    PS2X_PC(0x1FB160u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x1FB164u, 0x1FB160u);
        // 0x1fb164: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x1FB160u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x1FB168u);
}
