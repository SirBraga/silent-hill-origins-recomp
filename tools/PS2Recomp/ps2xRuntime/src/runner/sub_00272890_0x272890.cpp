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

// Function: sub_00272890
// Address: 0x272890 - 0x2728c8
void sub_00272890_0x272890(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00272890_0x272890");
#endif

    PS2X_PC(0x272890u);

    // 0x272890: 0x4103c  dsll32      $v0, $a0, 0
    PS2X_PC(0x272890u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 4) << (32 + 0));
    // 0x272894: 0x2103f  dsra32      $v0, $v0, 0
    PS2X_PC(0x272894u);
    SET_GPR_S64(ctx, 2, GPR_S64(ctx, 2) >> (32 + 0));
    // 0x272898: 0x4203f  dsra32      $a0, $a0, 0
    PS2X_PC(0x272898u);
    SET_GPR_S64(ctx, 4, GPR_S64(ctx, 4) >> (32 + 0));
    // 0x27289c: 0x3c037fff  lui         $v1, 0x7FFF
    PS2X_PC(0x27289cu);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)32767 << 16));
    // 0x2728a0: 0x22823  negu        $a1, $v0
    PS2X_PC(0x2728a0u);
    SET_GPR_S32(ctx, 5, (int32_t)SUB32(GPR_U32(ctx, 0), GPR_U32(ctx, 2)));
    // 0x2728a4: 0x3463ffff  ori         $v1, $v1, 0xFFFF
    PS2X_PC(0x2728a4u);
    SET_GPR_U64(ctx, 3, GPR_U64(ctx, 3) | (uint64_t)(uint16_t)65535);
    // 0x2728a8: 0x451025  or          $v0, $v0, $a1
    PS2X_PC(0x2728a8u);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 2) | GPR_U64(ctx, 5));
    // 0x2728ac: 0x832024  and         $a0, $a0, $v1
    PS2X_PC(0x2728acu);
    SET_GPR_U64(ctx, 4, GPR_U64(ctx, 4) & GPR_U64(ctx, 3));
    // 0x2728b0: 0x217c2  srl         $v0, $v0, 31
    PS2X_PC(0x2728b0u);
    SET_GPR_S32(ctx, 2, (int32_t)SRL32(GPR_U32(ctx, 2), 31));
    // 0x2728b4: 0x3c037ff0  lui         $v1, 0x7FF0
    PS2X_PC(0x2728b4u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)32752 << 16));
    // 0x2728b8: 0x822025  or          $a0, $a0, $v0
    PS2X_PC(0x2728b8u);
    SET_GPR_U64(ctx, 4, GPR_U64(ctx, 4) | GPR_U64(ctx, 2));
    // 0x2728bc: 0x642023  subu        $a0, $v1, $a0
    PS2X_PC(0x2728bcu);
    SET_GPR_S32(ctx, 4, (int32_t)SUB32(GPR_U32(ctx, 3), GPR_U32(ctx, 4)));
    // 0x2728c0: 0x3e00008  jr          $ra
    PS2X_PC(0x2728C0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x2728C4u, 0x2728C0u);
        // 0x2728c4: 0x417c2  srl         $v0, $a0, 31 (Delay Slot)
        SET_GPR_S32(ctx, 2, (int32_t)SRL32(GPR_U32(ctx, 4), 31));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x2728C0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x2728C8u);
}
