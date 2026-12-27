"""ee_postprocess.py <input folder> <output folder> [--restrict] [--keep=<list>]: cheaper bookkeeping in the generated EE code.

The generator stores the program counter in the context before every instruction, and the delay-slot state around every
delay slot. Only a few places can look at them: a call, a return, a checkpoint, a handler behind a memory access that is
not plain RAM. This pass keeps them in a local (PS2X_EE_FRAME in ps2_runtime_macros.h), which the compiler removes, and
stores the program counter in the context only where the code up to the next store of it can look.
  ctx->pc = N;                          PS2X_PC(N), or PS2X_PC_SYNC(N) when something in between can look
  in_delay_slot / branch_pc             PS2X_DELAY_BEGIN / PS2X_DELAY_END, kept in the context too in that same case
  runtime->eeCheckpointDue()            PS2X_EE_CHECKPOINT(), the same decision with its common outcome inline
--restrict also declares that guest memory and the context do not overlap.
--keep names a file with the functions to copy unchanged, one per line (# starts a comment): the ones for which
diagnostics/ee_postprocess_test.py found a difference.
"""
import os
import re
import sys

ASSIGN = re.compile(r"^(\s*)ctx->pc = (0[xX][0-9a-fA-F]+u);$")
ANY_ASSIGN = re.compile(r"^\s*ctx->pc = ")
BRANCH_PC = re.compile(r"^\s*ctx->branch_pc = (0[xX][0-9a-fA-F]+u);$")
OBSERVER = re.compile(r"\breturn\b|\bruntime\b|\bgoto\b|\bctx->pc\b|\bctx->in_delay_slot = (?!true|false)|ps2_stubs::|ps2_syscalls::|\(rdram, ctx")
# Constants of the game that became settings: file -> [(generated text, replacement)]; each must be there exactly once.
PATCHES = {
    # The shortest frame the game's clock accepts, 1/60 s: with more blanks a second it ran too fast (sho_framerate.cpp).
    "sub_001D6C08_0x1d6c08.cpp": [
        ("    PS2X_PC(0x1d6ea4u);\n    SET_GPR_U64(ctx, 1, GPR_U64(ctx, 1) | (uint64_t)(uint16_t)34953);\n",
         "    PS2X_PC(0x1d6ea4u);\n    SET_GPR_S32(ctx, 1, (int32_t)g_shoShortestFrameBits);\n"),
        ("// Function: sub_001D6C08\n", "extern uint32_t g_shoShortestFrameBits; // sho_framerate.cpp\n\n// Function: sub_001D6C08\n"),
    ],
}
SIGNATURE = re.compile(r"^void (\w+)\(uint8_t\* rdram, R5900Context\* ctx, PS2Runtime \*runtime\) \{$")


def is_code(line):
    text = line.strip()
    return bool(text) and not text.startswith("//") and not text.startswith("#")


def observed(lines, start):
    """Whether anything from `start` up to the next store of the program counter can look at it."""
    for line in lines[start:]:
        if line == "}":
            return True
        if ANY_ASSIGN.match(line):
            return False
        if is_code(line) and OBSERVER.search(line):
            return True
    return True


def convert(source, restrict=False):
    lines = source.split("\n")
    out = []
    in_function = False
    kept_delay_slot = False
    index = 0
    while index < len(lines):
        line = lines[index]
        signature = SIGNATURE.match(line)
        if signature:
            in_function = True
            if restrict:
                line = "void %s(uint8_t* __restrict rdram, R5900Context* __restrict ctx, PS2Runtime *runtime) {" % signature[1]
            out += [line, "    PS2X_EE_FRAME;"]
            index += 1
            continue
        if line == "}":
            in_function = False
        assign = ASSIGN.match(line) if in_function else None
        if assign:
            indent, value = assign.groups()
            if index + 2 < len(lines) and lines[index + 1].strip() == "ctx->in_delay_slot = true;":
                branch = BRANCH_PC.match(lines[index + 2])
                kept_delay_slot = observed(lines, index + 3)
                if kept_delay_slot:
                    out += ["%sPS2X_PC_SYNC(%s);" % (indent, value), lines[index + 1], lines[index + 2]]
                out.append("%sPS2X_DELAY_BEGIN(%s, %s);" % (indent, value, branch[1]))
                index += 3
                continue
            out.append("%s%s(%s);" % (indent, "PS2X_PC_SYNC" if observed(lines, index + 1) else "PS2X_PC", value))
        elif in_function and line.strip() == "ctx->in_delay_slot = false;":
            if kept_delay_slot:
                out.append(line)
            out.append(line.replace("ctx->in_delay_slot = false;", "PS2X_DELAY_END();"))
        elif in_function:
            out.append(line.replace("runtime->eeCheckpointDue()", "PS2X_EE_CHECKPOINT()"))
        else:
            out.append(line)
        index += 1
    return "\n".join(out)


def patch(name, text):
    for old, new in PATCHES.get(name, []):
        if text.count(old) != 1:
            sys.exit("%s: the text to patch is there %d times" % (name, text.count(old)))
        text = text.replace(old, new)
    return text


def main():
    folders = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(folders) != 2:
        sys.exit(__doc__)
    keep = set()
    for argument in sys.argv[1:]:
        if argument.startswith("--keep="):
            with open(argument[7:], encoding="utf-8") as f:
                keep |= {line.split("#")[0].strip() for line in f} - {""}
    names = os.listdir(folders[0])
    unknown = sorted(k for k in keep if k + ".cpp" not in names)
    if unknown:
        sys.exit("--keep names functions that are not there: " + " ".join(unknown))
    os.makedirs(folders[1], exist_ok=True)
    for name in sorted(names):
        if not name.startswith(("sub_", "entry_")) or not name.endswith(".cpp"):
            continue
        with open(os.path.join(folders[0], name), encoding="utf-8", newline="") as f:
            source = f.read()
        if "PS2X_EE_FRAME" in source:
            sys.exit(name + ": already converted")
        with open(os.path.join(folders[1], name), "w", encoding="utf-8", newline="") as f:
            f.write(patch(name, source if name[:-4] in keep else convert(source.replace("\r\n", "\n"), "--restrict" in sys.argv)))


if __name__ == "__main__":
    main()
