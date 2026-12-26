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

// Function: sub_00249BD0
// Address: 0x249bd0 - 0x249c28
void sub_00249BD0_0x249bd0(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00249BD0_0x249bd0");
#endif

    switch (ctx->pc) {
        case 0x249c1cu: goto label_249c1c;
        default: break;
    }

    PS2X_PC(0x249bd0u);

    // 0x249bd0: 0x3c02fffd  lui         $v0, 0xFFFD
    PS2X_PC(0x249bd0u);
    SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)65533 << 16));
    // 0x249bd4: 0x3c030003  lui         $v1, 0x3
    PS2X_PC(0x249bd4u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)3 << 16));
    // 0x249bd8: 0xe21021  addu        $v0, $a3, $v0
    PS2X_PC(0x249bd8u);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 7), GPR_U32(ctx, 2)));
    // 0x249bdc: 0x3463ff00  ori         $v1, $v1, 0xFF00
    PS2X_PC(0x249bdcu);
    SET_GPR_U64(ctx, 3, GPR_U64(ctx, 3) | (uint64_t)(uint16_t)65280);
    // 0x249be0: 0x431024  and         $v0, $v0, $v1
    PS2X_PC(0x249be0u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) & GPR_U64(ctx, 3));
    // 0x249be4: 0x30e7003f  andi        $a3, $a3, 0x3F
    PS2X_PC(0x249be4u);
    SET_GPR_U64(ctx, 7, GPR_U64(ctx, 7) & (uint64_t)(uint16_t)63);
    // 0x249be8: 0x73c00  sll         $a3, $a3, 16
    PS2X_PC(0x249be8u);
    SET_GPR_S32(ctx, 7, (int32_t)SLL32(GPR_U32(ctx, 7), 16));
    // 0x249bec: 0x21380  sll         $v0, $v0, 14
    PS2X_PC(0x249becu);
    SET_GPR_S32(ctx, 2, (int32_t)SLL32(GPR_U32(ctx, 2), 14));
    // 0x249bf0: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x249bf0u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x249bf4: 0x3108ffff  andi        $t0, $t0, 0xFFFF
    PS2X_PC(0x249bf4u);
    SET_GPR_U64(ctx, 8, GPR_U64(ctx, 8) & (uint64_t)(uint16_t)65535);
    // 0x249bf8: 0x471025  or          $v0, $v0, $a3
    PS2X_PC(0x249bf8u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) | GPR_U64(ctx, 7));
    // 0x249bfc: 0xafa50000  sw          $a1, 0x0($sp)
    PS2X_PC(0x249bfcu);
    WRITE32(ADD32(GPR_U32(ctx, 29), 0), GPR_U32(ctx, 5));
    // 0x249c00: 0x481025  or          $v0, $v0, $t0
    PS2X_PC(0x249c00u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) | GPR_U64(ctx, 8));
    // 0x249c04: 0xafa60004  sw          $a2, 0x4($sp)
    PS2X_PC(0x249c04u);
    WRITE32(ADD32(GPR_U32(ctx, 29), 4), GPR_U32(ctx, 6));
    // 0x249c08: 0xffbf0010  sd          $ra, 0x10($sp)
    PS2X_PC(0x249c08u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 16), GPR_U64(ctx, 31));
    // 0x249c0c: 0x3a0282d  daddu       $a1, $sp, $zero
    PS2X_PC(0x249c0cu);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 29) + (uint64_t)GPR_U64(ctx, 0));
    // 0x249c10: 0xafa20008  sw          $v0, 0x8($sp)
    PS2X_PC(0x249c10u);
    WRITE32(ADD32(GPR_U32(ctx, 29), 8), GPR_U32(ctx, 2));
    // 0x249c14: 0xc0935aa  jal         func_24D6A8
    PS2X_PC(0x249C14u);
    SET_GPR_U32(ctx, 31, 0x249C1Cu);
    PS2X_DELAY_BEGIN(0x249C18u, 0x249C14u);
    // 0x249c18: 0x2406000c  addiu       $a2, $zero, 0xC (Delay Slot)
    SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 0), 12));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x24D6A8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x24D6A8u, 0x249C14u, 0x249C1Cu)) {
        return;
    }
    PS2X_PC(0x249C1Cu);
label_249c1c:
    // 0x249c1c: 0xdfbf0010  ld          $ra, 0x10($sp)
    PS2X_PC(0x249c1cu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 16)));
    // 0x249c20: 0x3e00008  jr          $ra
    PS2X_PC(0x249C20u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x249C24u, 0x249C20u);
        // 0x249c24: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x249C20u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x249C28u);
}
