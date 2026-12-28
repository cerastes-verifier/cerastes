#!/usr/bin/env python3
"""Audit Q1's programs: what the gcc and clang ASan binaries do, and what a driver says (no prover: silicon_timeout)."""
import os, subprocess, sys

W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library"
S = W + "/build/cxx-library/s1"
A = S + "/edg-backend-A/q2140"
AU = A + "/audit"
DRIVER = os.environ.get("PNEW", A + "/m/out/cerastes")
ST = ["--stdlib=libstdc++"]
CASES = [
    ("F1 a4/curs.c", "a4", "curs.c", ["-Iinc"]),
    ("F1 a4/dots.c", "a4", "dots.c", ["-Iinc"]),
    ("F1 a4/only.c", "a4", "only.c", ["-Iinc"]),
    ("F1 a4/rev.c", "a4", "rev.c", ["-Iinc"]),
    ("F1 a4/two.c", "a4", "two.c", ["-Iinc"]),
    ("F1 al/a.c", "al", "a.c", ["-Iinc"]),
    ("F1 al/b.c", "al", "b.c", ["-Iinc"]),
    ("F1 al/c.c", "al", "c.c", ["-Iinc"]),
    ("F2 b/drm", "b/drm", "p.c", ["-II"]),
    ("F2 b/lnk", "b/lnk", "p.c", ["-II"]),
    ("F2 b/inp", "b/inp", "p.c", ["-II"]),
    ("F3 cx/offsetof", "cx", "offsetof.cpp", ["-II1", "-II2"]),
    ("F3 cx/VLIBC_STDLIB_H", "cx", "VLIBC_STDLIB_H.cpp", ["-II1", "-II2"]),
    ("F4 abs/p.c", "abs", "p.c", ["-Iinc"]),
    ("F4 vb/abs.c (no -I)", "vb", "abs.c", []),
    ("F5 hmap/p.c", "hmap", "p.c", ["-Im.hmap"]),
    ("F6 gch/p.c (stated)", "gch", "p.c", ["-Iinc"]),
    ("F8 dbg default", "dbg", "p.cpp", ["-Iinc"]),
    ("F8 dbg libstdc++", "dbg", "p.cpp", ["-Iinc", "@lib"]),
    ("F9 sfx/foo", "sfx/p", "foo.c", ["-I../i1", "-I../i2"]),
    ("F9 sfx/foo.c inc", "sfx", "foo.c", ["-Iinc"]),
    ("F9 sfx/curses.c", "sfx", "curses.c", ["-Iinc"]),
    ("F9 sfx/ncurses.c", "sfx", "ncurses.c", ["-Iinc"]),
    ("F10 -I=dir", "a4", "only.c", ["-I=inc"]),
]
only = sys.argv[1:]
env = dict(os.environ)
for name, d, prog, args in CASES:
    if only and not any(o in name for o in only):
        continue
    cwd = AU + "/" + d
    cxx = prog.endswith(".cpp")
    lib = "@lib" in args or name.startswith("F3")
    plain = [a for a in args if a != "@lib"]
    seen = []
    for cc in (["g++", "clang++-21"] if cxx else ["gcc", "clang-21"]):
        cmd = [cc, "-std=c++20" if cxx else "-std=c23", *plain, "-I" + W + "/include", "-fsanitize=address", "-w", "-g",
               prog, "-o", "bin-" + cc]
        if cc == "clang++-21" and lib:
            cmd.insert(1, "--stdlib=libstdc++")
        r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=300)
        if r.returncode:
            seen.append("%s: no build" % cc)
            continue
        r = subprocess.run(["./bin-" + cc], cwd=cwd, capture_output=True, text=True, errors="replace", timeout=60)
        seen.append("%s: %s" % (cc, "OUT-OF-BOUNDS" if "AddressSanitizer" in r.stderr else "clean"))
        os.remove(cwd + "/bin-" + cc)
    cmd = [S + "/tools/memrun", "timeout", "400", DRIVER, "verify", prog, "--cerastes_verify_selftest=silicon_timeout",
           *plain]
    if lib:
        cmd.append("--stdlib=libstdc++")
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, errors="replace")
    out = r.stdout + r.stderr
    errors = [l for l in out.splitlines() if "error" in l]
    if r.returncode == 3 and "Silicon did not finish" in out and "error #" not in out:
        verdict = "accepted"
    else:
        verdict = "rc=%d %s" % (r.returncode, errors[0].replace(W, "W")[:330] if errors else "?")
    print("%-24s %s\n    %s" % (name, "; ".join(seen), verdict), flush=True)
