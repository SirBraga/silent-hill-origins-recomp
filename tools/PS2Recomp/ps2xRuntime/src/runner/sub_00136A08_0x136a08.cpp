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

// Function: sub_00136A08
// Address: 0x136a08 - 0x136cc8
void sub_00136A08_0x136a08(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00136A08_0x136a08");
#endif

    switch (ctx->pc) {
        case 0x136a30u: goto label_136a30;
        case 0x136a3cu: goto label_136a3c;
        case 0x136a48u: goto label_136a48;
        case 0x136a54u: goto label_136a54;
        case 0x136a60u: goto label_136a60;
        case 0x136a6cu: goto label_136a6c;
        case 0x136a78u: goto label_136a78;
        case 0x136a84u: goto label_136a84;
        case 0x136a90u: goto label_136a90;
        case 0x136a9cu: goto label_136a9c;
        case 0x136aa8u: goto label_136aa8;
        case 0x136ab4u: goto label_136ab4;
        case 0x136ac0u: goto label_136ac0;
        case 0x136accu: goto label_136acc;
        case 0x136ad8u: goto label_136ad8;
        case 0x136ae4u: goto label_136ae4;
        case 0x136af0u: goto label_136af0;
        case 0x136afcu: goto label_136afc;
        case 0x136b08u: goto label_136b08;
        case 0x136b14u: goto label_136b14;
        case 0x136b20u: goto label_136b20;
        case 0x136b30u: goto label_136b30;
        case 0x136b54u: goto label_136b54;
        case 0x136b68u: goto label_136b68;
        case 0x136b78u: goto label_136b78;
        case 0x136b88u: goto label_136b88;
        case 0x136b98u: goto label_136b98;
        case 0x136ba8u: goto label_136ba8;
        case 0x136bb8u: goto label_136bb8;
        case 0x136bc8u: goto label_136bc8;
        case 0x136bd8u: goto label_136bd8;
        case 0x136be8u: goto label_136be8;
        case 0x136bf8u: goto label_136bf8;
        case 0x136c08u: goto label_136c08;
        case 0x136c18u: goto label_136c18;
        case 0x136c28u: goto label_136c28;
        case 0x136c38u: goto label_136c38;
        case 0x136c48u: goto label_136c48;
        case 0x136c58u: goto label_136c58;
        case 0x136c68u: goto label_136c68;
        case 0x136c78u: goto label_136c78;
        case 0x136c88u: goto label_136c88;
        case 0x136c98u: goto label_136c98;
        case 0x136ca8u: goto label_136ca8;
        case 0x136cb8u: goto label_136cb8;
        default: break;
    }

    PS2X_PC(0x136a08u);

    // 0x136a08: 0x27bdffe0  addiu       $sp, $sp, -0x20
    PS2X_PC(0x136a08u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967264));
    // 0x136a0c: 0x3402ffff  ori         $v0, $zero, 0xFFFF
    PS2X_PC(0x136a0cu);
    SET_GPR_U64(ctx, 2, GPR_U64(ctx, 0) | (uint64_t)(uint16_t)65535);
    // 0x136a10: 0x7fb00010  sq          $s0, 0x10($sp)
    PS2X_PC(0x136a10u);
    WRITE128(ADD32(GPR_U32(ctx, 29), 16), GPR_VEC(ctx, 16));
    // 0x136a14: 0x14a200a8  bne         $a1, $v0, . + 4 + (0xA8 << 2)
    PS2X_PC(0x136A14u);
    {
        const bool branch_taken_0x136a14 = (GPR_U64(ctx, 5) != GPR_U64(ctx, 2));
        PS2X_DELAY_BEGIN(0x136A18u, 0x136A14u);
        // 0x136a18: 0xffbf0000  sd          $ra, 0x0($sp) (Delay Slot)
        WRITE64(ADD32(GPR_U32(ctx, 29), 0), GPR_U64(ctx, 31));
        PS2X_DELAY_END();
        if (branch_taken_0x136a14) {
            PS2X_PC_SYNC(0x136CB8u);
            goto label_136cb8;
        }
    }
    PS2X_PC(0x136A1Cu);
    // 0x136a1c: 0x5080004f  beql        $a0, $zero, . + 4 + (0x4F << 2)
    PS2X_PC(0x136A1Cu);
    {
        const bool branch_taken_0x136a1c = (GPR_U64(ctx, 4) == GPR_U64(ctx, 0));
        if (branch_taken_0x136a1c) {
            PS2X_DELAY_BEGIN(0x136A20u, 0x136A1Cu);
            // 0x136a20: 0x3c04006b  lui         $a0, 0x6B (Delay Slot)
            SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
            PS2X_DELAY_END();
            PS2X_PC_SYNC(0x136B5Cu);
            goto label_136b5c;
        }
    }
    PS2X_PC(0x136A24u);
    // 0x136a24: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a24u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a28: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A28u);
    SET_GPR_U32(ctx, 31, 0x136A30u);
    PS2X_DELAY_BEGIN(0x136A2Cu, 0x136A28u);
    // 0x136a2c: 0x248446a0  addiu       $a0, $a0, 0x46A0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18080));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A28u, 0x136A30u)) {
        return;
    }
    PS2X_PC(0x136A30u);
label_136a30:
    // 0x136a30: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a30u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a34: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A34u);
    SET_GPR_U32(ctx, 31, 0x136A3Cu);
    PS2X_DELAY_BEGIN(0x136A38u, 0x136A34u);
    // 0x136a38: 0x248446a8  addiu       $a0, $a0, 0x46A8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18088));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A34u, 0x136A3Cu)) {
        return;
    }
    PS2X_PC(0x136A3Cu);
label_136a3c:
    // 0x136a3c: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a3cu);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a40: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A40u);
    SET_GPR_U32(ctx, 31, 0x136A48u);
    PS2X_DELAY_BEGIN(0x136A44u, 0x136A40u);
    // 0x136a44: 0x248446b0  addiu       $a0, $a0, 0x46B0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18096));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A40u, 0x136A48u)) {
        return;
    }
    PS2X_PC(0x136A48u);
label_136a48:
    // 0x136a48: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a48u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a4c: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A4Cu);
    SET_GPR_U32(ctx, 31, 0x136A54u);
    PS2X_DELAY_BEGIN(0x136A50u, 0x136A4Cu);
    // 0x136a50: 0x248446b8  addiu       $a0, $a0, 0x46B8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18104));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A4Cu, 0x136A54u)) {
        return;
    }
    PS2X_PC(0x136A54u);
label_136a54:
    // 0x136a54: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a54u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a58: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A58u);
    SET_GPR_U32(ctx, 31, 0x136A60u);
    PS2X_DELAY_BEGIN(0x136A5Cu, 0x136A58u);
    // 0x136a5c: 0x248446c0  addiu       $a0, $a0, 0x46C0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18112));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A58u, 0x136A60u)) {
        return;
    }
    PS2X_PC(0x136A60u);
label_136a60:
    // 0x136a60: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a60u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a64: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A64u);
    SET_GPR_U32(ctx, 31, 0x136A6Cu);
    PS2X_DELAY_BEGIN(0x136A68u, 0x136A64u);
    // 0x136a68: 0x248446c8  addiu       $a0, $a0, 0x46C8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18120));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A64u, 0x136A6Cu)) {
        return;
    }
    PS2X_PC(0x136A6Cu);
label_136a6c:
    // 0x136a6c: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a6cu);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a70: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A70u);
    SET_GPR_U32(ctx, 31, 0x136A78u);
    PS2X_DELAY_BEGIN(0x136A74u, 0x136A70u);
    // 0x136a74: 0x248446d0  addiu       $a0, $a0, 0x46D0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18128));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A70u, 0x136A78u)) {
        return;
    }
    PS2X_PC(0x136A78u);
label_136a78:
    // 0x136a78: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a78u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a7c: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A7Cu);
    SET_GPR_U32(ctx, 31, 0x136A84u);
    PS2X_DELAY_BEGIN(0x136A80u, 0x136A7Cu);
    // 0x136a80: 0x248446d8  addiu       $a0, $a0, 0x46D8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18136));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A7Cu, 0x136A84u)) {
        return;
    }
    PS2X_PC(0x136A84u);
label_136a84:
    // 0x136a84: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a84u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a88: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A88u);
    SET_GPR_U32(ctx, 31, 0x136A90u);
    PS2X_DELAY_BEGIN(0x136A8Cu, 0x136A88u);
    // 0x136a8c: 0x248446e0  addiu       $a0, $a0, 0x46E0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18144));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A88u, 0x136A90u)) {
        return;
    }
    PS2X_PC(0x136A90u);
label_136a90:
    // 0x136a90: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a90u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136a94: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136A94u);
    SET_GPR_U32(ctx, 31, 0x136A9Cu);
    PS2X_DELAY_BEGIN(0x136A98u, 0x136A94u);
    // 0x136a98: 0x248446e8  addiu       $a0, $a0, 0x46E8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18152));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136A94u, 0x136A9Cu)) {
        return;
    }
    PS2X_PC(0x136A9Cu);
label_136a9c:
    // 0x136a9c: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136a9cu);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136aa0: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136AA0u);
    SET_GPR_U32(ctx, 31, 0x136AA8u);
    PS2X_DELAY_BEGIN(0x136AA4u, 0x136AA0u);
    // 0x136aa4: 0x248446f0  addiu       $a0, $a0, 0x46F0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18160));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136AA0u, 0x136AA8u)) {
        return;
    }
    PS2X_PC(0x136AA8u);
label_136aa8:
    // 0x136aa8: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136aa8u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136aac: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136AACu);
    SET_GPR_U32(ctx, 31, 0x136AB4u);
    PS2X_DELAY_BEGIN(0x136AB0u, 0x136AACu);
    // 0x136ab0: 0x248446f8  addiu       $a0, $a0, 0x46F8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18168));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136AACu, 0x136AB4u)) {
        return;
    }
    PS2X_PC(0x136AB4u);
label_136ab4:
    // 0x136ab4: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136ab4u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136ab8: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136AB8u);
    SET_GPR_U32(ctx, 31, 0x136AC0u);
    PS2X_DELAY_BEGIN(0x136ABCu, 0x136AB8u);
    // 0x136abc: 0x24844700  addiu       $a0, $a0, 0x4700 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18176));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136AB8u, 0x136AC0u)) {
        return;
    }
    PS2X_PC(0x136AC0u);
label_136ac0:
    // 0x136ac0: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136ac0u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136ac4: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136AC4u);
    SET_GPR_U32(ctx, 31, 0x136ACCu);
    PS2X_DELAY_BEGIN(0x136AC8u, 0x136AC4u);
    // 0x136ac8: 0x24844708  addiu       $a0, $a0, 0x4708 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18184));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136AC4u, 0x136ACCu)) {
        return;
    }
    PS2X_PC(0x136ACCu);
label_136acc:
    // 0x136acc: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136accu);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136ad0: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136AD0u);
    SET_GPR_U32(ctx, 31, 0x136AD8u);
    PS2X_DELAY_BEGIN(0x136AD4u, 0x136AD0u);
    // 0x136ad4: 0x24844710  addiu       $a0, $a0, 0x4710 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18192));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136AD0u, 0x136AD8u)) {
        return;
    }
    PS2X_PC(0x136AD8u);
label_136ad8:
    // 0x136ad8: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136ad8u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136adc: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136ADCu);
    SET_GPR_U32(ctx, 31, 0x136AE4u);
    PS2X_DELAY_BEGIN(0x136AE0u, 0x136ADCu);
    // 0x136ae0: 0x24844718  addiu       $a0, $a0, 0x4718 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18200));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136ADCu, 0x136AE4u)) {
        return;
    }
    PS2X_PC(0x136AE4u);
label_136ae4:
    // 0x136ae4: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136ae4u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136ae8: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136AE8u);
    SET_GPR_U32(ctx, 31, 0x136AF0u);
    PS2X_DELAY_BEGIN(0x136AECu, 0x136AE8u);
    // 0x136aec: 0x24844720  addiu       $a0, $a0, 0x4720 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18208));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136AE8u, 0x136AF0u)) {
        return;
    }
    PS2X_PC(0x136AF0u);
label_136af0:
    // 0x136af0: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136af0u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136af4: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136AF4u);
    SET_GPR_U32(ctx, 31, 0x136AFCu);
    PS2X_DELAY_BEGIN(0x136AF8u, 0x136AF4u);
    // 0x136af8: 0x24844728  addiu       $a0, $a0, 0x4728 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18216));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136AF4u, 0x136AFCu)) {
        return;
    }
    PS2X_PC(0x136AFCu);
label_136afc:
    // 0x136afc: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136afcu);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136b00: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136B00u);
    SET_GPR_U32(ctx, 31, 0x136B08u);
    PS2X_DELAY_BEGIN(0x136B04u, 0x136B00u);
    // 0x136b04: 0x24844730  addiu       $a0, $a0, 0x4730 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18224));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136B00u, 0x136B08u)) {
        return;
    }
    PS2X_PC(0x136B08u);
label_136b08:
    // 0x136b08: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136b08u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136b0c: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136B0Cu);
    SET_GPR_U32(ctx, 31, 0x136B14u);
    PS2X_DELAY_BEGIN(0x136B10u, 0x136B0Cu);
    // 0x136b10: 0x24844738  addiu       $a0, $a0, 0x4738 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18232));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136B0Cu, 0x136B14u)) {
        return;
    }
    PS2X_PC(0x136B14u);
label_136b14:
    // 0x136b14: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136b14u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136b18: 0xc07fbe6  jal         func_1FEF98
    PS2X_PC(0x136B18u);
    SET_GPR_U32(ctx, 31, 0x136B20u);
    PS2X_DELAY_BEGIN(0x136B1Cu, 0x136B18u);
    // 0x136b1c: 0x24844740  addiu       $a0, $a0, 0x4740 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18240));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEF98u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEF98u, 0x136B18u, 0x136B20u)) {
        return;
    }
    PS2X_PC(0x136B20u);
label_136b20:
    // 0x136b20: 0x3c100069  lui         $s0, 0x69
    PS2X_PC(0x136b20u);
    SET_GPR_S32(ctx, 16, (int32_t)((uint32_t)105 << 16));
    // 0x136b24: 0x2610e418  addiu       $s0, $s0, -0x1BE8
    PS2X_PC(0x136b24u);
    SET_GPR_S32(ctx, 16, (int32_t)ADD32(GPR_U32(ctx, 16), 4294960152));
    // 0x136b28: 0xc07f26a  jal         func_1FC9A8
    PS2X_PC(0x136B28u);
    SET_GPR_U32(ctx, 31, 0x136B30u);
    PS2X_DELAY_BEGIN(0x136B2Cu, 0x136B28u);
    // 0x136b2c: 0x200202d  daddu       $a0, $s0, $zero (Delay Slot)
    SET_GPR_U64(ctx, 4, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FC9A8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FC9A8u, 0x136B28u, 0x136B30u)) {
        return;
    }
    PS2X_PC(0x136B30u);
label_136b30:
    // 0x136b30: 0x3c03006b  lui         $v1, 0x6B
    PS2X_PC(0x136b30u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)107 << 16));
    // 0x136b34: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136b34u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136b38: 0x3c060013  lui         $a2, 0x13
    PS2X_PC(0x136b38u);
    SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)19 << 16));
    // 0x136b3c: 0xac624748  sw          $v0, 0x4748($v1)
    PS2X_PC(0x136b3cu);
    do { uint32_t _value = static_cast<uint32_t>(GPR_U32(ctx, 2)); ps2TraceGuestWrite(rdram, 0x6B4748u, 4u, _value, 0u, "WRITE32", ctx); FAST_WRITE32(0x6B4748u, _value); } while (0);
    // 0x136b40: 0x24844750  addiu       $a0, $a0, 0x4750
    PS2X_PC(0x136b40u);
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18256));
    // 0x136b44: 0x200282d  daddu       $a1, $s0, $zero
    PS2X_PC(0x136b44u);
    SET_GPR_U64(ctx, 5, (uint64_t)GPR_U64(ctx, 16) + (uint64_t)GPR_U64(ctx, 0));
    // 0x136b48: 0x24c66cc8  addiu       $a2, $a2, 0x6CC8
    PS2X_PC(0x136b48u);
    SET_GPR_S32(ctx, 6, (int32_t)ADD32(GPR_U32(ctx, 6), 27848));
    // 0x136b4c: 0xc07f86a  jal         func_1FE1A8
    PS2X_PC(0x136B4Cu);
    SET_GPR_U32(ctx, 31, 0x136B54u);
    PS2X_DELAY_BEGIN(0x136B50u, 0x136B4Cu);
    // 0x136b50: 0x24071bf0  addiu       $a3, $zero, 0x1BF0 (Delay Slot)
    SET_GPR_S32(ctx, 7, (int32_t)ADD32(GPR_U32(ctx, 0), 7152));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FE1A8u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FE1A8u, 0x136B4Cu, 0x136B54u)) {
        return;
    }
    PS2X_PC(0x136B54u);
label_136b54:
    // 0x136b54: 0x10000059  b           . + 4 + (0x59 << 2)
    PS2X_PC(0x136B54u);
    {
        const bool branch_taken_0x136b54 = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x136B58u, 0x136B54u);
        // 0x136b58: 0x7bb00010  lq          $s0, 0x10($sp) (Delay Slot)
        SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
        PS2X_DELAY_END();
        if (branch_taken_0x136b54) {
            PS2X_PC_SYNC(0x136CBCu);
            goto label_136cbc;
        }
    }
    PS2X_PC(0x136B5Cu);
label_136b5c:
    // 0x136b5c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136b5cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136b60: 0xc07f5cc  jal         func_1FD730
    PS2X_PC(0x136B60u);
    SET_GPR_U32(ctx, 31, 0x136B68u);
    PS2X_DELAY_BEGIN(0x136B64u, 0x136B60u);
    // 0x136b64: 0x24844750  addiu       $a0, $a0, 0x4750 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18256));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FD730u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FD730u, 0x136B60u, 0x136B68u)) {
        return;
    }
    PS2X_PC(0x136B68u);
label_136b68:
    // 0x136b68: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136b68u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136b6c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136b6cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136b70: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136B70u);
    SET_GPR_U32(ctx, 31, 0x136B78u);
    PS2X_DELAY_BEGIN(0x136B74u, 0x136B70u);
    // 0x136b74: 0x24844740  addiu       $a0, $a0, 0x4740 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18240));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136B70u, 0x136B78u)) {
        return;
    }
    PS2X_PC(0x136B78u);
label_136b78:
    // 0x136b78: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136b78u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136b7c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136b7cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136b80: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136B80u);
    SET_GPR_U32(ctx, 31, 0x136B88u);
    PS2X_DELAY_BEGIN(0x136B84u, 0x136B80u);
    // 0x136b84: 0x24844738  addiu       $a0, $a0, 0x4738 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18232));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136B80u, 0x136B88u)) {
        return;
    }
    PS2X_PC(0x136B88u);
label_136b88:
    // 0x136b88: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136b88u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136b8c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136b8cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136b90: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136B90u);
    SET_GPR_U32(ctx, 31, 0x136B98u);
    PS2X_DELAY_BEGIN(0x136B94u, 0x136B90u);
    // 0x136b94: 0x24844730  addiu       $a0, $a0, 0x4730 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18224));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136B90u, 0x136B98u)) {
        return;
    }
    PS2X_PC(0x136B98u);
label_136b98:
    // 0x136b98: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136b98u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136b9c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136b9cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136ba0: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136BA0u);
    SET_GPR_U32(ctx, 31, 0x136BA8u);
    PS2X_DELAY_BEGIN(0x136BA4u, 0x136BA0u);
    // 0x136ba4: 0x24844728  addiu       $a0, $a0, 0x4728 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18216));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136BA0u, 0x136BA8u)) {
        return;
    }
    PS2X_PC(0x136BA8u);
label_136ba8:
    // 0x136ba8: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136ba8u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136bac: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136bacu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136bb0: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136BB0u);
    SET_GPR_U32(ctx, 31, 0x136BB8u);
    PS2X_DELAY_BEGIN(0x136BB4u, 0x136BB0u);
    // 0x136bb4: 0x24844720  addiu       $a0, $a0, 0x4720 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18208));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136BB0u, 0x136BB8u)) {
        return;
    }
    PS2X_PC(0x136BB8u);
label_136bb8:
    // 0x136bb8: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136bb8u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136bbc: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136bbcu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136bc0: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136BC0u);
    SET_GPR_U32(ctx, 31, 0x136BC8u);
    PS2X_DELAY_BEGIN(0x136BC4u, 0x136BC0u);
    // 0x136bc4: 0x24844718  addiu       $a0, $a0, 0x4718 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18200));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136BC0u, 0x136BC8u)) {
        return;
    }
    PS2X_PC(0x136BC8u);
label_136bc8:
    // 0x136bc8: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136bc8u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136bcc: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136bccu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136bd0: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136BD0u);
    SET_GPR_U32(ctx, 31, 0x136BD8u);
    PS2X_DELAY_BEGIN(0x136BD4u, 0x136BD0u);
    // 0x136bd4: 0x24844710  addiu       $a0, $a0, 0x4710 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18192));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136BD0u, 0x136BD8u)) {
        return;
    }
    PS2X_PC(0x136BD8u);
label_136bd8:
    // 0x136bd8: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136bd8u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136bdc: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136bdcu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136be0: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136BE0u);
    SET_GPR_U32(ctx, 31, 0x136BE8u);
    PS2X_DELAY_BEGIN(0x136BE4u, 0x136BE0u);
    // 0x136be4: 0x24844708  addiu       $a0, $a0, 0x4708 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18184));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136BE0u, 0x136BE8u)) {
        return;
    }
    PS2X_PC(0x136BE8u);
label_136be8:
    // 0x136be8: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136be8u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136bec: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136becu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136bf0: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136BF0u);
    SET_GPR_U32(ctx, 31, 0x136BF8u);
    PS2X_DELAY_BEGIN(0x136BF4u, 0x136BF0u);
    // 0x136bf4: 0x24844700  addiu       $a0, $a0, 0x4700 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18176));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136BF0u, 0x136BF8u)) {
        return;
    }
    PS2X_PC(0x136BF8u);
label_136bf8:
    // 0x136bf8: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136bf8u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136bfc: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136bfcu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c00: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C00u);
    SET_GPR_U32(ctx, 31, 0x136C08u);
    PS2X_DELAY_BEGIN(0x136C04u, 0x136C00u);
    // 0x136c04: 0x248446f8  addiu       $a0, $a0, 0x46F8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18168));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C00u, 0x136C08u)) {
        return;
    }
    PS2X_PC(0x136C08u);
label_136c08:
    // 0x136c08: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c08u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c0c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c0cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c10: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C10u);
    SET_GPR_U32(ctx, 31, 0x136C18u);
    PS2X_DELAY_BEGIN(0x136C14u, 0x136C10u);
    // 0x136c14: 0x248446f0  addiu       $a0, $a0, 0x46F0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18160));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C10u, 0x136C18u)) {
        return;
    }
    PS2X_PC(0x136C18u);
label_136c18:
    // 0x136c18: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c18u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c1c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c1cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c20: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C20u);
    SET_GPR_U32(ctx, 31, 0x136C28u);
    PS2X_DELAY_BEGIN(0x136C24u, 0x136C20u);
    // 0x136c24: 0x248446e8  addiu       $a0, $a0, 0x46E8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18152));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C20u, 0x136C28u)) {
        return;
    }
    PS2X_PC(0x136C28u);
label_136c28:
    // 0x136c28: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c28u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c2c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c2cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c30: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C30u);
    SET_GPR_U32(ctx, 31, 0x136C38u);
    PS2X_DELAY_BEGIN(0x136C34u, 0x136C30u);
    // 0x136c34: 0x248446e0  addiu       $a0, $a0, 0x46E0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18144));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C30u, 0x136C38u)) {
        return;
    }
    PS2X_PC(0x136C38u);
label_136c38:
    // 0x136c38: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c38u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c3c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c3cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c40: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C40u);
    SET_GPR_U32(ctx, 31, 0x136C48u);
    PS2X_DELAY_BEGIN(0x136C44u, 0x136C40u);
    // 0x136c44: 0x248446d8  addiu       $a0, $a0, 0x46D8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18136));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C40u, 0x136C48u)) {
        return;
    }
    PS2X_PC(0x136C48u);
label_136c48:
    // 0x136c48: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c48u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c4c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c4cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c50: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C50u);
    SET_GPR_U32(ctx, 31, 0x136C58u);
    PS2X_DELAY_BEGIN(0x136C54u, 0x136C50u);
    // 0x136c54: 0x248446d0  addiu       $a0, $a0, 0x46D0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18128));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C50u, 0x136C58u)) {
        return;
    }
    PS2X_PC(0x136C58u);
label_136c58:
    // 0x136c58: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c58u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c5c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c5cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c60: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C60u);
    SET_GPR_U32(ctx, 31, 0x136C68u);
    PS2X_DELAY_BEGIN(0x136C64u, 0x136C60u);
    // 0x136c64: 0x248446c8  addiu       $a0, $a0, 0x46C8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18120));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C60u, 0x136C68u)) {
        return;
    }
    PS2X_PC(0x136C68u);
label_136c68:
    // 0x136c68: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c68u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c6c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c6cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c70: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C70u);
    SET_GPR_U32(ctx, 31, 0x136C78u);
    PS2X_DELAY_BEGIN(0x136C74u, 0x136C70u);
    // 0x136c74: 0x248446c0  addiu       $a0, $a0, 0x46C0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18112));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C70u, 0x136C78u)) {
        return;
    }
    PS2X_PC(0x136C78u);
label_136c78:
    // 0x136c78: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c78u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c7c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c7cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c80: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C80u);
    SET_GPR_U32(ctx, 31, 0x136C88u);
    PS2X_DELAY_BEGIN(0x136C84u, 0x136C80u);
    // 0x136c84: 0x248446b8  addiu       $a0, $a0, 0x46B8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18104));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C80u, 0x136C88u)) {
        return;
    }
    PS2X_PC(0x136C88u);
label_136c88:
    // 0x136c88: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c88u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c8c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c8cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136c90: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136C90u);
    SET_GPR_U32(ctx, 31, 0x136C98u);
    PS2X_DELAY_BEGIN(0x136C94u, 0x136C90u);
    // 0x136c94: 0x248446b0  addiu       $a0, $a0, 0x46B0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18096));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136C90u, 0x136C98u)) {
        return;
    }
    PS2X_PC(0x136C98u);
label_136c98:
    // 0x136c98: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136c98u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136c9c: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136c9cu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136ca0: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136CA0u);
    SET_GPR_U32(ctx, 31, 0x136CA8u);
    PS2X_DELAY_BEGIN(0x136CA4u, 0x136CA0u);
    // 0x136ca4: 0x248446a8  addiu       $a0, $a0, 0x46A8 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18088));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136CA0u, 0x136CA8u)) {
        return;
    }
    PS2X_PC(0x136CA8u);
label_136ca8:
    // 0x136ca8: 0x3c04006b  lui         $a0, 0x6B
    PS2X_PC(0x136ca8u);
    SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)107 << 16));
    // 0x136cac: 0x24050002  addiu       $a1, $zero, 0x2
    PS2X_PC(0x136cacu);
    SET_GPR_S32(ctx, 5, (int32_t)ADD32(GPR_U32(ctx, 0), 2));
    // 0x136cb0: 0xc07fbec  jal         func_1FEFB0
    PS2X_PC(0x136CB0u);
    SET_GPR_U32(ctx, 31, 0x136CB8u);
    PS2X_DELAY_BEGIN(0x136CB4u, 0x136CB0u);
    // 0x136cb4: 0x248446a0  addiu       $a0, $a0, 0x46A0 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 4), 18080));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FEFB0u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FEFB0u, 0x136CB0u, 0x136CB8u)) {
        return;
    }
    PS2X_PC(0x136CB8u);
label_136cb8:
    // 0x136cb8: 0x7bb00010  lq          $s0, 0x10($sp)
    PS2X_PC(0x136cb8u);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 16)));
label_136cbc:
    // 0x136cbc: 0xdfbf0000  ld          $ra, 0x0($sp)
    PS2X_PC(0x136cbcu);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 0)));
    // 0x136cc0: 0x3e00008  jr          $ra
    PS2X_PC(0x136CC0u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x136CC4u, 0x136CC0u);
        // 0x136cc4: 0x27bd0020  addiu       $sp, $sp, 0x20 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 32));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x136CC0u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC_SYNC(0x136CC8u);
}
