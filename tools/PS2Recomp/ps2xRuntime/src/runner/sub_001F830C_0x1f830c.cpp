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

// Function: sub_001F830C
// Address: 0x1f830c - 0x1f8314
void sub_001F830C_0x1f830c(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {
    PS2X_EE_FRAME;
#ifdef PS2_FUNCTION_LOG_TRACKER
    PS_LOG_ENTRY("sub_001F830C_0x1f830c");
#endif

    PS2X_PC(0x1f830cu);

    // 0x1f830c: 0x1000ffec  b           . + 4 + (-0x14 << 2)
    PS2X_PC(0x1F830Cu);
    {
        const bool branch_taken_0x1f830c = (GPR_U64(ctx, 0) == GPR_U64(ctx, 0));
        if (branch_taken_0x1f830c) {
            PS2X_PC_SYNC(0x1F82C0u);
            return;
        }
    }
    PS2X_PC_SYNC(0x1F8314u);
}
