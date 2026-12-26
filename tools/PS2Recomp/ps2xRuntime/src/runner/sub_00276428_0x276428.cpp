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

// Function: sub_00276428
// Address: 0x276428 - 0x276450
void sub_00276428_0x276428(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00276428_0x276428");
#endif

    switch (ctx->pc) {
        case 0x276428u: goto label_276428;
        case 0x27642cu: goto label_27642c;
        case 0x276430u: goto label_276430;
        case 0x276434u: goto label_276434;
        case 0x276438u: goto label_276438;
        case 0x27643cu: goto label_27643c;
        case 0x276440u: goto label_276440;
        case 0x276444u: goto label_276444;
        case 0x276448u: goto label_276448;
        case 0x27644cu: goto label_27644c;
        default: break;
    }

    PS2X_PC(0x276428u);

label_276428:
    // 0x276428: 0x3c030073  lui         $v1, 0x73
    PS2X_PC(0x276428u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)115 << 16));
label_27642c:
    // 0x27642c: 0x27bdfff0  addiu       $sp, $sp, -0x10
    PS2X_PC(0x27642cu);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967280));
label_276430:
    // 0x276430: 0x8c6210d4  lw          $v0, 0x10D4($v1)
    PS2X_PC(0x276430u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 3), 4308)));
label_276434:
    // 0x276434: 0xffbf0000  sd          $ra, 0x0($sp)
    PS2X_PC_SYNC(0x276434u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
label_276438:
    // 0x276438: 0x40f809  jalr        $v0
label_27643c:
    if (ctx->pc == 0x27643Cu) {
        PS2X_PC_SYNC(0x276440u);
        goto label_276440;
    }
    PS2X_PC(0x276438u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 2);
        SET_GPR_U32(ctx, 31, 0x276440u);
        ctx->pc = jumpTarget;
        if (!runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x276438u, 0x276440u, PS2Runtime::GuestBranchKind::IndirectCall, "JALR")) {
            return;
        }
    }
    PS2X_PC(0x276440u);
label_276440:
    // 0x276440: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC_SYNC(0x276440u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
label_276444:
    // 0x276444: 0x3e00008  jr          $ra
label_276448:
    if (ctx->pc == 0x276448u) {
        PS2X_DELAY_BEGIN(0x276448u, 0x276444u);
        // 0x276448: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        PS2X_PC_SYNC(0x27644Cu);
        goto label_27644c;
    }
    PS2X_PC(0x276444u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x276448u, 0x276444u);
        // 0x276448: 0x27bd0010  addiu       $sp, $sp, 0x10 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x276444u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x27644Cu);
label_27644c:
    // 0x27644c: 0x0  nop
    PS2X_PC(0x27644cu);
    // NOP
    PS2X_PC_SYNC(0x276450u);
}
