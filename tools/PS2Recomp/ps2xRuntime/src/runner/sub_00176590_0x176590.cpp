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

// Function: sub_00176590
// Address: 0x176590 - 0x176620
void sub_00176590_0x176590(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_00176590_0x176590");
#endif

    switch (ctx->pc) {
        case 0x1765bcu: goto label_1765bc;
        case 0x17660cu: goto label_17660c;
        default: break;
    }

    PS2X_PC(0x176590u);

    // 0x176590: 0x27bdffc0  addiu       $sp, $sp, -0x40
    PS2X_PC(0x176590u);
    SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 4294967232));
    // 0x176594: 0x52880  sll         $a1, $a1, 2
    PS2X_PC(0x176594u);
    SET_GPR_S32(ctx, 5, (int32_t)SLL32(GPR_U32(ctx, 5), 2));
    // 0x176598: 0x7fb00030  sq          $s0, 0x30($sp)
    PS2X_PC(0x176598u);
    WRITE128(ADD32(GPR_U32(ctx, 29), 48), GPR_VEC(ctx, 16));
    // 0x17659c: 0x2482005c  addiu       $v0, $a0, 0x5C
    PS2X_PC(0x17659cu);
    SET_GPR_S32(ctx, 2, (int32_t)ADD32(GPR_U32(ctx, 4), 92));
    // 0x1765a0: 0xffbf0020  sd          $ra, 0x20($sp)
    PS2X_PC(0x1765a0u);
    WRITE64(ADD32(GPR_U32(ctx, 29), 32), GPR_U64(ctx, 31));
    // 0x1765a4: 0x458021  addu        $s0, $v0, $a1
    PS2X_PC(0x1765a4u);
    SET_GPR_S32(ctx, 16, (int32_t)ADD32(GPR_U32(ctx, 2), GPR_U32(ctx, 5)));
    // 0x1765a8: 0x8e030000  lw          $v1, 0x0($s0)
    PS2X_PC(0x1765a8u);
    SET_GPR_S32(ctx, 3, (int32_t)READ32(ADD32(GPR_U32(ctx, 16), 0)));
    // 0x1765ac: 0x50600018  beql        $v1, $zero, . + 4 + (0x18 << 2)
    PS2X_PC(0x1765ACu);
    {
        const bool branch_taken_0x1765ac = (GPR_U64(ctx, 3) == GPR_U64(ctx, 0));
        if (branch_taken_0x1765ac) {
            PS2X_DELAY_BEGIN(0x1765B0u, 0x1765ACu);
            // 0x1765b0: 0x7bb00030  lq          $s0, 0x30($sp) (Delay Slot)
            SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 48)));
            PS2X_DELAY_END();
            PS2X_PC_SYNC(0x176610u);
            goto label_176610;
        }
    }
    PS2X_PC(0x1765B4u);
    // 0x1765b4: 0xc04f0cc  jal         func_13C330
    PS2X_PC(0x1765B4u);
    SET_GPR_U32(ctx, 31, 0x1765BCu);
    PS2X_PC_SYNC(0x13C330u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x13C330u, 0x1765B4u, 0x1765BCu)) {
        return;
    }
    PS2X_PC(0x1765BCu);
label_1765bc:
    // 0x1765bc: 0x8e040000  lw          $a0, 0x0($s0)
    PS2X_PC(0x1765bcu);
    SET_GPR_S32(ctx, 4, (int32_t)READ32(ADD32(GPR_U32(ctx, 16), 0)));
    // 0x1765c0: 0x3c03006b  lui         $v1, 0x6B
    PS2X_PC(0x1765c0u);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)107 << 16));
    // 0x1765c4: 0x8c6542d8  lw          $a1, 0x42D8($v1)
    PS2X_PC(0x1765c4u);
    SET_GPR_S32(ctx, 5, (int32_t)FAST_READ32(0x6B42D8u));
    // 0x1765c8: 0xafa40000  sw          $a0, 0x0($sp)
    PS2X_PC(0x1765c8u);
    WRITE32(ADD32(GPR_U32(ctx, 29), 0), GPR_U32(ctx, 4));
    // 0x1765cc: 0x3c030070  lui         $v1, 0x70
    PS2X_PC(0x1765ccu);
    SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)112 << 16));
    // 0x1765d0: 0x8c641a70  lw          $a0, 0x1A70($v1)
    PS2X_PC(0x1765d0u);
    SET_GPR_S32(ctx, 4, (int32_t)FAST_READ32(0x701A70u));
    // 0x1765d4: 0x68430007  ldl         $v1, 0x7($v0)
    PS2X_PC(0x1765d4u);
    { uint32_t addr = ADD32(GPR_U32(ctx, 2), 7); uint32_t aligned_addr = addr & ~7u; uint32_t offset = addr & 7u; uint64_t mem = READ64(aligned_addr); uint32_t shift = (7u - offset) << 3; uint64_t keepMask = (shift == 0) ? 0ull : ((1ull << shift) - 1ull); SET_GPR_U64(ctx, 3, (GPR_U64(ctx, 3) & keepMask) | (mem << shift)); }
    // 0x1765d8: 0x6c430000  ldr         $v1, 0x0($v0)
    PS2X_PC(0x1765d8u);
    { uint32_t addr = ADD32(GPR_U32(ctx, 2), 0); uint32_t aligned_addr = addr & ~7u; uint32_t offset = addr & 7u; uint64_t mem = READ64(aligned_addr); uint32_t shift = offset << 3; uint64_t keepMask = (offset == 0) ? 0ull : (0xFFFFFFFFFFFFFFFFull << ((8u - offset) << 3)); SET_GPR_U64(ctx, 3, (GPR_U64(ctx, 3) & keepMask) | (mem >> shift)); }
    // 0x1765dc: 0x8c460008  lw          $a2, 0x8($v0)
    PS2X_PC(0x1765dcu);
    SET_GPR_S32(ctx, 6, (int32_t)READ32(ADD32(GPR_U32(ctx, 2), 8)));
    // 0x1765e0: 0xb3a3000b  sdl         $v1, 0xB($sp)
    PS2X_PC(0x1765e0u);
    { uint32_t addr = ADD32(GPR_U32(ctx, 29), 11); uint32_t aligned_addr = addr & ~7u; uint32_t offset = addr & 7u; uint32_t shift = (7u - offset) << 3; uint64_t mask = 0xFFFFFFFFFFFFFFFFull >> shift; uint64_t old_data = READ64(aligned_addr); uint64_t val = GPR_U64(ctx, 3); uint64_t new_data = (old_data & ~mask) | ((val >> shift) & mask); WRITE64(aligned_addr, new_data); }
    // 0x1765e4: 0xb7a30004  sdr         $v1, 0x4($sp)
    PS2X_PC(0x1765e4u);
    { uint32_t addr = ADD32(GPR_U32(ctx, 29), 4); uint32_t aligned_addr = addr & ~7u; uint32_t offset = addr & 7u; uint32_t shift = offset << 3; uint64_t mask = 0xFFFFFFFFFFFFFFFFull << shift; uint64_t old_data = READ64(aligned_addr); uint64_t val = GPR_U64(ctx, 3); uint64_t new_data = (old_data & ~mask) | ((val << shift) & mask); WRITE64(aligned_addr, new_data); }
    // 0x1765e8: 0xafa6000c  sw          $a2, 0xC($sp)
    PS2X_PC(0x1765e8u);
    WRITE32(ADD32(GPR_U32(ctx, 29), 12), GPR_U32(ctx, 6));
    // 0x1765ec: 0xafa50010  sw          $a1, 0x10($sp)
    PS2X_PC(0x1765ecu);
    WRITE32(ADD32(GPR_U32(ctx, 29), 16), GPR_U32(ctx, 5));
    // 0x1765f0: 0x10a40006  beq         $a1, $a0, . + 4 + (0x6 << 2)
    PS2X_PC(0x1765F0u);
    {
        const bool branch_taken_0x1765f0 = (GPR_U64(ctx, 5) == GPR_U64(ctx, 4));
        PS2X_DELAY_BEGIN(0x1765F4u, 0x1765F0u);
        // 0x1765f4: 0xafbd0014  sw          $sp, 0x14($sp) (Delay Slot)
        WRITE32(ADD32(GPR_U32(ctx, 29), 20), GPR_U32(ctx, 29));
        PS2X_DELAY_END();
        if (branch_taken_0x1765f0) {
            PS2X_PC_SYNC(0x17660Cu);
            goto label_17660c;
        }
    }
    PS2X_PC(0x1765F8u);
    // 0x1765f8: 0x8ca20000  lw          $v0, 0x0($a1)
    PS2X_PC(0x1765f8u);
    SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 5), 0)));
    // 0x1765fc: 0x10400004  beqz        $v0, . + 4 + (0x4 << 2)
    PS2X_PC(0x1765FCu);
    {
        const bool branch_taken_0x1765fc = (GPR_U64(ctx, 2) == GPR_U64(ctx, 0));
        PS2X_DELAY_BEGIN(0x176600u, 0x1765FCu);
        // 0x176600: 0x7bb00030  lq          $s0, 0x30($sp) (Delay Slot)
        SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 48)));
        PS2X_DELAY_END();
        if (branch_taken_0x1765fc) {
            PS2X_PC_SYNC(0x176610u);
            goto label_176610;
        }
    }
    PS2X_PC(0x176604u);
    // 0x176604: 0xc07fd18  jal         func_1FF460
    PS2X_PC(0x176604u);
    SET_GPR_U32(ctx, 31, 0x17660Cu);
    PS2X_DELAY_BEGIN(0x176608u, 0x176604u);
    // 0x176608: 0x27a40010  addiu       $a0, $sp, 0x10 (Delay Slot)
    SET_GPR_S32(ctx, 4, (int32_t)ADD32(GPR_U32(ctx, 29), 16));
    PS2X_DELAY_END();
    PS2X_PC_SYNC(0x1FF460u);
    if (!ps2xDirectCall(runtime, rdram, ctx, 0x1FF460u, 0x176604u, 0x17660Cu)) {
        return;
    }
    PS2X_PC(0x17660Cu);
label_17660c:
    // 0x17660c: 0x7bb00030  lq          $s0, 0x30($sp)
    PS2X_PC(0x17660cu);
    SET_GPR_VEC(ctx, 16, READ128(ADD32(GPR_U32(ctx, 29), 48)));
label_176610:
    // 0x176610: 0xdfbf0020  ld          $ra, 0x20($sp)
    PS2X_PC(0x176610u);
    SET_GPR_U64(ctx, 31, READ64(ADD32(GPR_U32(ctx, 29), 32)));
    // 0x176614: 0x3e00008  jr          $ra
    PS2X_PC(0x176614u);
    {
        const uint32_t jumpTarget = GPR_U32(ctx, 31);
        PS2X_DELAY_BEGIN(0x176618u, 0x176614u);
        // 0x176618: 0x27bd0040  addiu       $sp, $sp, 0x40 (Delay Slot)
        SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 64));
        PS2X_DELAY_END();
        ctx->pc = jumpTarget;
        #if defined(PS2X_STRICT_RETURN_DIAGNOSTICS) && PS2X_STRICT_RETURN_DIAGNOSTICS
        (void)runtime->dispatchGuestBranch(rdram, ctx, jumpTarget, 0x176614u, 0u, PS2Runtime::GuestBranchKind::Return, "JR $ra");
        return;
        #else
        ctx->pc = jumpTarget;
        return;
        #endif
    }
    PS2X_PC(0x17661Cu);
    // 0x17661c: 0x0  nop
    PS2X_PC(0x17661cu);
    // NOP
    PS2X_PC_SYNC(0x176620u);
}
