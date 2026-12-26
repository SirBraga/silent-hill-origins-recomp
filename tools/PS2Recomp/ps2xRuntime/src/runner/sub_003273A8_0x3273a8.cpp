#include "ps2_runtime.h"
#include "ps2_syscalls.h"
#include "ps2_stubs.h"
#ifdef _DEBUG
#include "ps2_log.h"
#endif

void sub_003273A8_0x3273a8(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef _DEBUG
    PS_LOG_ENTRY("sub_003273A8_0x3273a8");
#endif
    ctx->pc = getRegU32(ctx, 31);
    ps2_syscalls::InitAlarm(rdram, ctx, runtime); 
}
