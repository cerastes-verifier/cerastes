#!/usr/bin/env python3
"""-E -P and -E -dM with a base <cerastes.h> and a candidate one: identical or not.  usage: compare.py <base-include> <new-include>"""
import os, subprocess, sys

W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s17"
S = W + "/build/s17/s1"
HERE = S + "/il-analyst/item1"
base, new = sys.argv[1], sys.argv[2]
G161 = S + "/tools/g++-16.1"
C161 = S + "/tools/gcc-16.1"

CXX = []  # (name, compiler argv, std options)
for name, cc, stds in [
    ("clang++-21", ["clang++-21"], [["-std=c++17"], ["-std=c++20"], ["-std=c++26"]]),
    ("g++-15", ["g++-15"], [["-std=c++17"], ["-std=c++20"]]),
    ("g++-16", ["g++-16"], [["-std=c++17"], ["-std=c++20"], ["-std=c++26"], ["-std=c++26", "-fcontracts"]]),
    ("g++-16.1", [G161], [["-std=c++17"], ["-std=c++20"], ["-std=c++26"], ["-std=c++26", "-fcontracts"]]),
]:
    for s in stds:
        CXX.append((name, cc, s))
C = []
for name, cc in [("clang-21", ["clang-21"]), ("gcc-15", ["gcc-15"]), ("gcc-16", ["gcc-16"]), ("gcc-16.1", [C161])]:
    for s in ["-std=c11", "-std=c23"]:
        C.append((name, cc, [s]))

def run(argv):
    p = subprocess.run(argv, cwd=W, capture_output=True, text=True, timeout=120)
    return p.returncode, p.stdout, p.stderr

compared = 0
differ = []
unsorted_dm = 0
errors = []
for lang, matrix, files in [("c++", CXX, ["only.cpp", "used.cpp"]), ("c", C, ["only.c", "used.c"])]:
    defines = [[]] + ([["-DCERASTES_RUN_CONTRACTS=1"], ["-DCERASTES_RUN_CONTRACTS=2"], ["-DCERASTES_RUN_CONTRACTS=7"]] if lang == "c" else [])
    for name, cc, std in matrix:
        for f in files:
            for flag in ["-isystem", "-I"]:
                for d in defines:
                    for mode in [["-E", "-P"], ["-E", "-dM"]]:
                        out = []
                        for inc, dd in [(base, []), (new, d)]:
                            rc, o, e = run(cc + std + dd + ["-x", lang, flag, inc] + mode + [f"{HERE}/{f}"])
                            if rc != 0 or not o.strip():
                                errors.append(f"{name} {std} {f} {d} {mode}: rc={rc} {e[:300]}")
                            if mode[1] == "-dM":
                                # the define itself is in the -dM list of the side that has it
                                o = "\n".join(l for l in o.split("\n") if not l.startswith("#define CERASTES_RUN_CONTRACTS "))
                            out.append(o)
                        compared += 1
                        label = f"{name} {' '.join(std)} {flag} {f} {''.join(d) or '-'} {' '.join(mode)}"
                        if mode[1] == "-dM":
                            if out[0] != out[1] and sorted(out[0].split("\n")) == sorted(out[1].split("\n")):
                                unsorted_dm += 1
                            if sorted(out[0].split("\n")) != sorted(out[1].split("\n")):
                                differ.append(label)
                        elif out[0] != out[1]:
                            differ.append(label)
print(f"compared {compared}; differ {len(differ)}; -dM equal only after sorting {unsorted_dm}; commands failing or empty {len(errors)}")
for l in differ[:12]:
    print("  differ:", l)
for l in errors[:12]:
    print("  error:", l)
