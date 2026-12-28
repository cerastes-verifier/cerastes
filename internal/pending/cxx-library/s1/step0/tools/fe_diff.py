#!/usr/bin/env python3
"""Every golden, frontend-diag, frontend-ok and frontend-refused test with a C++ mode, by the harness's own command,
under each scratch driver; outputs normalized (library and include paths) and compared with the first's; the golden
tests are also compared with their golden file.  usage: fe_diff.py <out dir> <variant>..."""
import concurrent.futures, os, re, subprocess, sys
from pathlib import Path
sys.dont_write_bytecode = True
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library")
S = W / "build/cxx-library/s1"
A = S / "il-analyst"
TREE = A / "tree"
sys.path.insert(0, str(TREE / "scripts"))
import run_tests as rt
out = Path(sys.argv[1]).resolve()
variants = sys.argv[2:]
envs = {}
for v in variants:
    ef = A / "env" / f"{v}.sh"
    rt.ENV_SH = ef
    e = rt.load_env()
    e["ANALYST_ENV_SH"] = str(ef)
    e["CERASTES_EDG_SRC"] = str(W / "third_party/edg")
    envs[v] = e

def norm(s):
    s = s.replace("/usr/lib/llvm-21/include/c++/v1", "<CXXLIB>")
    return re.sub(r"/usr/include/(x86_64-linux-gnu/)?c\+\+/1[56]", "<CXXLIB>", s)

def commands(f, exp, mode):
    if exp.kind == "golden":
        return rt.walk_command(f, mode)
    if exp.kind == "frontend-diag":
        return rt.diag_command(f, mode)
    if exp.kind == "frontend-refused":
        return rt.refused_command(f, exp)
    return [str(rt.ROOT / "scripts" / "cpfe.sh"), rt.MODE_OPTIONS[mode], "--no_code_gen", str(f)]

def one(f, exp, mode):
    res = {}
    for v in variants:
        d = out / "cwd" / v
        d.mkdir(parents=True, exist_ok=True)
        # cpfe writes *.int.c beside the working directory: run from a directory of its own, with relative paths resolved
        cmd = commands(f, exp, mode)
        cmd = [str(rt.ROOT / c) if (c == rt.rel(f)) else c for c in cmd]
        r = subprocess.run(["nice", "-n", "19", *cmd], cwd=d, env=envs[v], capture_output=True, text=True, timeout=600)
        txt = r.stdout + "\n--stderr--\n" + r.stderr
        txt = txt.replace(str(rt.ROOT) + "/", "")
        res[v] = (r.returncode, norm(txt), r.stdout, r.stderr)
    return f, exp, mode, res

sel = rt.discover(rt.default_paths())
jobs = []
for f in sorted(sel.tests):
    exp = rt.read_header(f)
    if not isinstance(exp, rt.Expectation) or f.suffix == ".vpr" or exp.platform not in (None, rt.HOST_PLATFORM):
        continue
    if exp.kind not in ("golden", "frontend-diag", "frontend-ok", "frontend-refused"):
        continue
    if exp.kind == "frontend-refused":
        jobs.append((f, exp, None))
    elif "c++20" in exp.modes:
        jobs.append((f, exp, "c++20"))
print(len(jobs), "front-end tests", flush=True)
rows = []
with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:
    for f, exp, mode, res in pool.map(lambda j: one(*j), jobs):
        base = variants[0]
        golden_cmp = {}
        if exp.kind == "golden":
            gp = rt.golden_path(f, mode, exp.modes)
            gt = rt.read_exact(gp)
            for v in variants:
                actual = rt.golden_text(res[v][2].replace(str(rt.ROOT) + "/", ""), res[v][3].replace(str(rt.ROOT) + "/", ""))
                golden_cmp[v] = "golden-ok" if actual == gt else "golden-differs"
        for v in variants[1:]:
            same = res[v][0] == res[base][0] and res[v][1] == res[base][1]
            rows.append((rt.rel(f), exp.kind, mode or "-", v, res[base][0], res[v][0], "same" if same else "differs",
                         golden_cmp.get(base, "-"), golden_cmp.get(v, "-")))
            if not same:
                for vv in (base, v):
                    p = out / "diff" / (rt.rel(f) + f".{vv}.txt")
                    p.parent.mkdir(parents=True, exist_ok=True)
                    p.write_text(res[vv][1])
(out / "fe-results.tsv").write_text("".join("\t".join(map(str, r)) + "\n" for r in rows))
print("DONE", len(rows), flush=True)
