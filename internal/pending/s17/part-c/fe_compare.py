#!/usr/bin/env python3
"""The same with the front end's preprocessor, as `cerastes verify` runs it (both readings) and as cerastes-fe.sh runs it.
usage: fe_compare.py <base-include> <new-include>"""
import os, re, subprocess, sys

W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s17"
S = W + "/build/s17/s1"
HERE = S + "/il-analyst/item1"
base, new = sys.argv[1], sys.argv[2]
TOOL = W + "/build/cerastes"

def run(argv):
    p = subprocess.run(argv, cwd=W, capture_output=True, text=True, timeout=120, env=dict(os.environ, TMPDIR=S + "/tmp"))
    return p.returncode, p.stdout, p.stderr

def clean(text):
    # line markers name the header's path and line numbers; blank lines follow the header's line count
    return "\n".join(l for l in text.split("\n") if l.strip() and not re.match(r"#(line)? \d+", l))

compared = 0
differ, errors = [], []
for std, f_list in [("c++20", ["only.cpp", "used.cpp"]), ("c23", ["only.c", "used.c"])]:
    rc, o, e = run([TOOL, "--cerastes_print_edg_command", std])
    edg = o.split("\n")[:-1]
    live = "--sys_include=" + W + "/include"
    assert live in edg, edg
    for f in f_list:
        for d in [[], ["-DCERASTES_RUN_CONTRACTS=1"], ["-DCERASTES_RUN_CONTRACTS=2"], ["-DCERASTES_RUN_CONTRACTS=7"]]:
            for reading in ["annotated", "erased"]:
                out = []
                for inc, dd in [(base, []), (new, d)]:
                    args = ["--sys_include=" + inc if a == live else a for a in edg]
                    rc, o, e = run([TOOL, "--cerastes_preprocess", reading, "cerastes"] + args + dd + ["-E", f"{HERE}/{f}"])
                    if rc != 0 or "cerastes_probe_end" not in o and f.startswith("used") or not clean(o):
                        errors.append(f"{std} {f} {d} {reading} {inc}: rc={rc} {e[:300]}")
                    assert f"{inc}/cerastes.h" in o, (inc, o[:500])  # the header asked for is the one read
                    out.append(clean(o))
                compared += 1
                if out[0] != out[1]:
                    differ.append(f"verify-reading {reading} {std} {f} {''.join(d) or '-'}")
        # the run-time header is never opened by the front end
        args = ["--sys_include=" + new if a == live else a for a in edg]
        for d in [["-DCERASTES_RUN_CONTRACTS=2"]]:
            for reading in ["annotated", "erased"]:
                rc, o, e = run([TOOL, "--cerastes_preprocess", reading, "cerastes"] + args + d + ["-E", f"{HERE}/{f}"])
                compared += 1
                if "cerastes_run.h" in o:
                    differ.append(f"cerastes_run.h opened: {reading} {std} {f} {d}")
# cerastes-fe.sh (the walk mode's front end), with its own include directory replaced by hand
refusals, accepted = set(), []
rc, o, e = run(["bash", "-c", f". {W}/build/env.sh; printf '%s\\n' \"$CERASTES_FE\" \"$EDG_CLANG_VER_SCRAPE\" \"$EDG_CLANG_INCL_SCRAPE\" \"$EDG_CLANG_CINCL_SCRAPE\""])
fe, ver, cxxinc, cinc = o.split("\n")[:4]
for mode, incs, f_list in [("--c++20", cxxinc, ["only.cpp", "used.cpp"]), ("--c23", cinc, ["only.c", "used.c"])]:
    for f in f_list:
        out = []
        for inc in [base, new]:
            sysinc = ["--sys_include=" + x for x in incs.split(":") if x] + ["--sys_include=" + inc]
            rc, o, e = run([fe, "--clang_version=" + ver] + sysinc + [mode, "-E", f"{HERE}/{f}"])
            if rc != 0 or not clean(o):
                errors.append(f"cerastes-fe {mode} {f}: rc={rc} {e[:300]}")
            assert f"{inc}/cerastes.h" in o
            out.append(clean(o))
            for d in ["-DCERASTES_RUN_CONTRACTS=1", "-DCERASTES_RUN_CONTRACTS=2"]:
                rc, o, e = run([fe, "--clang_version=" + ver] + sysinc + [mode, "-E", d, f"{HERE}/{f}"])
                refusals.add((rc, e.strip()[:80]))
                accepted.extend([f"{mode} {f} {d}"] if rc == 0 or o.strip() else [])
        compared += 1
        if out[0] != out[1]:
            differ.append(f"cerastes-fe {mode} {f}")
print(f"compared {compared}; differ {len(differ)}; commands failing or empty {len(errors)}")
for l in differ[:12]:
    print("  differ:", l)
for l in errors[:6]:
    print("  error:", l)
print("cerastes-fe with the define: accepted", len(accepted), "; refusals:", sorted(refusals)[:3])
