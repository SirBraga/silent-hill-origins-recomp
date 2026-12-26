"""ee_postprocess_test.py <generated code> <converted code> <work folder> [--every N] [--offset N] [--runs N] [--lto after|both] [--seeds A,B] [function ...]

Builds and runs ee_postprocess_test.cpp over the functions named, or over one in every N of all of them. Functions that
only forward to a stub or a syscall of the runtime are left out: they have no code of their own to compare.
--lto compiles and links the converted code, or both, as the game is (ThinLTO). The same folder given twice with
"--lto after" shows what the compiler alone changes.
"""
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__)).replace("\\", "/")
RT = os.path.abspath(HERE + "/../../tools/PS2Recomp").replace("\\", "/")
PER_UNIT = 60


def option(name, default, kind=int):
    if name not in sys.argv:
        return default
    i = sys.argv.index(name)
    value = kind(sys.argv[i + 1])
    del sys.argv[i:i + 2]
    return value


def flags():
    for entry in json.load(open(RT + "/out/rt/compile_commands.json")):
        if "ps2EntryRunner.dir/Unity/unity_9_" in entry["file"].replace("\\", "/"):
            command = re.sub(r" -Winvalid-pch.*", "", entry["command"]).replace(" -flto=thin", "")
            return command, entry["directory"]
    sys.exit("no compile command for the generated code")


def main():
    every, offset, runs = option("--every", 1), option("--offset", 0), option("--runs", 24)
    lto, seeds = option("--lto", "", str), option("--seeds", "0", str)
    before, after, work = (os.path.abspath(p).replace("\\", "/") for p in sys.argv[1:4])
    names = sorted(n for n in os.listdir(before) if re.match(r"(sub|entry)_\w+\.cpp$", n))
    sys.stdout.reconfigure(line_buffering=True)
    if sys.argv[4:]:
        names = [n for n in names if any(w in n for w in sys.argv[4:])]
    chosen, callees = [], set()
    for name in names[offset::every]:
        source = open("%s/%s" % (before, name), encoding="utf-8").read()
        function = re.search(r"^void (\w+)\(uint8_t\* rdram", source, re.M)
        if not function or "ps2_stubs::" in source or "ps2_syscalls::" in source:
            continue
        start = int(re.search(r"0x([0-9a-fA-F]+)$", function[1])[1], 16)
        entries = {int(v, 16) for v in re.findall(r"case (0x[0-9a-fA-F]+)u?:", source)} - {start}
        chosen.append((name, function[1], [start] + sorted(entries)))
        callees |= set(re.findall(r"^\s+((?:sub|entry)_\w+)\(rdram, ctx, runtime\)", source, re.M))
    os.makedirs(work, exist_ok=True)
    units = [HERE + "/ee_postprocess_test.cpp"]
    head = '#include <stdexcept>\n#include "ps2_runtime_macros.h"\n#include "ps2_runtime.h"\n#include "ps2_syscalls.h"\n#include "ps2_stubs.h"\n'
    for i in range(0, len(chosen), PER_UNIT):
        for side, folder in (("before", before), ("after", after)):
            path = "%s/%s_%d.cpp" % (work, side, i // PER_UNIT)
            with open(path, "w", encoding="utf-8") as f:
                f.write(head + "#include <ps2_recompiled_functions.h>\n#include <ps2_recompiled_stubs.h>\n")
                for name, function, _ in chosen[i:i + PER_UNIT]:
                    # Only the definition is renamed: calls by name reach the stand-ins in table.cpp.
                    source = open("%s/%s" % (folder, name), encoding="utf-8").read()
                    f.write(re.sub(r"^void %s\(" % function, "void %s_%s(" % (side, function), source, count=1, flags=re.M) + "\n")
            units.append(path)
    table = work + "/table.cpp"
    signature = "(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)"
    with open(table, "w") as f:
        f.write('#include "ps2_runtime.h"\nstruct Case { const char *name; PS2Runtime::RecompiledFunction before, after; const uint32_t *entries; uint32_t count; };\n')
        for _, function, entries in chosen:
            f.write("void before_%s%s;\nvoid after_%s%s;\n" % (function, signature, function, signature))
            f.write("static const uint32_t e_%s[] = {%s};\n" % (function, ",".join(map(hex, entries))))
        f.write("void ee_test_callee%s;\n" % signature)
        f.writelines("void %s%s { ee_test_callee(rdram, ctx, runtime); }\n" % (c, signature) for c in sorted(callees))
        f.write("extern const Case g_cases[] = {\n")
        f.writelines('{"%s", before_%s, after_%s, e_%s, %d},\n' % (c[1], c[1], c[1], c[1], len(c[2])) for c in chosen)
        f.write("};\nextern const uint32_t g_caseCount = %d;\n" % len(chosen))
    units.append(table)
    command, directory = flags()
    exe = work + "/ee_postprocess_test.exe"
    ninja = ["rule cc", "  command = %s $extra -o $out -c $in" % command.replace("$", "$$"), "rule ld",
             "  command = %s %s -static -o $out @$out.rsp" % (command.split()[0], "-march=x86-64-v2 -O3 -DNDEBUG -flto=thin -Wl,--thinlto-jobs=6" if lto else ""), "  rspfile = $out.rsp", "  rspfile_content = $in"]
    objects = []
    for unit in units:
        objects.append("%s/%s.o" % (work, os.path.basename(unit)))
        ninja.append("build %s: cc %s" % (objects[-1].replace(":", "$:"), unit.replace(":", "$:")))
        name = os.path.basename(unit)
        if unit == units[0]:
            ninja.append("  extra = -fno-access-control")
        elif lto == "both" or (lto and name.startswith("after_")):
            ninja.append("  extra = -flto=thin")
    ninja.append("build %s: ld %s" % (exe.replace(":", "$:"), " ".join(o.replace(":", "$:") for o in objects)))
    with open(work + "/build.ninja", "w") as f:
        f.write("\n".join(ninja) + "\n")
    print(len(chosen), "functions in", len(units), "units", flush=True)
    built = subprocess.run(["ninja", "-j6", "-f", work + "/build.ninja"], cwd=directory, capture_output=True, text=True)
    if built.returncode:
        sys.exit(built.stdout[-5000:])
    parts = 6
    result = 0
    for seed in seeds.split(","):
        environment = dict(os.environ, EE_TEST_SEED=seed)
        running = [subprocess.Popen([exe, str(runs), str(i), str(parts)], env=environment) for i in range(parts)]
        result = max([result] + [p.wait() for p in running])
    sys.exit(result)


if __name__ == "__main__":
    main()
