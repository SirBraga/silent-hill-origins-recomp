#!/usr/bin/env bash
# Regenerates the statically recompiled IOP module code (tools/PS2Recomp/ps2xIOP/src/emulator/black_iop_recompiled.inc,
# the file name the emulator includes; the contents are this game's) and rebuilds the runner. Same workflow as Black.
#
# Module text comes from the IRX files of the extracted disc, at the addresses the game loads them at. RWA.IRX has no
# address: it moves with PS2X_IOP_RPC_PAYBACK (0x45300, or 0x46300 when off), so its code works at any base.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
D="$ROOT/recomp/disc/MODULES"
OUT="$ROOT/tools/PS2Recomp/ps2xIOP/src/emulator/black_iop_recompiled.inc"
MODULES=(SIO2MAN.IRX@10000 DBCMAN.IRX@11900 SIO2D.IRX@18400 PADMAN.IRX@1b900 LIBSD.IRX@26900 SDRDRV.IRX@2c600
         CDVDSTM.IRX@2ec00 RTFSSIOP.IRX@33800 MC2_D.IRX@e4800 RWA.IRX)
python3 "$ROOT/ps2recomp/diagnostics/iop_recompile.py" "$OUT" "${MODULES[@]/#/$D/}"
touch "$ROOT/tools/PS2Recomp/ps2xIOP/src/emulator/iop_emulator.cpp"
ninja -C "$ROOT/tools/PS2Recomp/out/rt" -j"${J:-6}" ps2EntryRunner
