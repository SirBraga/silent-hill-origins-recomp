// VU0's microprograms run in recompiled blocks (direct::emitBlock), which do not keep the sticky Z/S/U/O bits of the
// status register. The EE could read those with CFC2, so the runtime leaves the blocks off on VU0 unless the game is known
// not to: they were most of VU0's cycles in the interpreter.
//
// This game never does. In the whole executable CFC2 names vi1, vi2, FBRST (vi28) and VPU-STAT (vi29); none reads the
// status, MAC or clipping flags (vi16 to vi18). Its microprograms read the status register in four places, all of them
// FSAND vi5, 1: the zero flag of the last result, which the blocks keep.
//
//   SHO_VU0_BLOCKS=0   leaves the blocks off, as before
#include "ps2_runtime.h"
#include "game_overrides.h"
#include "runtime/ps2_vu1.h"

#include <cstdlib>

namespace
{
    void applyShoVu0Flags(PS2Runtime &)
    {
        const char *blocks = std::getenv("SHO_VU0_BLOCKS");
        VU1Interpreter::setVu0FlagsUnobserved(!(blocks && blocks[0] == '0'));
    }
}

PS2_REGISTER_GAME_OVERRIDE("Silent Hill Origins VU0 blocks", "SLUS_217.31", 0x001F61E0u, 0u, applyShoVu0Flags)
