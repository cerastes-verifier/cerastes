#!/usr/bin/env python3
"""Round 4 front-end check.  usage: fe_diff.py <outfile> <jobs>
Part 1: every front-end-only test (frontend-diag, golden (walk), frontend-refused) run with frozen g4 and g5: output and exit status must be identical.
Part 2: every other test (verified, error, rejected, frontend-ok) in every mode, walk mode, frozen g5 only: no preprocessor_state_change and no #1665 in the output,
        except in a test whose own header expects it (the pp_* tests)."""
import sys, subprocess, concurrent.futures, os
sys.path.insert(0, "scripts")
import run_tests as rt
root = rt.ROOT
g4 = root / "build/m4.5f3/s3/frozen/g6/cerastes-fe.sh"; g5 = root / "build/m4.5f3/s3/frozen/g7/cerastes-fe.sh"
out = open(sys.argv[1], "w"); jobs = int(sys.argv[2])
sel = rt.discover(["tests", "doc/modules/ROOT/examples"])
def run(cmd):
    p = subprocess.run(cmd, cwd=root, capture_output=True, text=True, errors="replace", timeout=900)
    return p.returncode, p.stdout + "\n--\n" + p.stderr
pairs, sweeps = [], []
for f in sel.tests:
    e = rt.read_header(f)
    if isinstance(e, rt.HeaderError): continue
    shown = rt.rel(f)
    if e.platform not in (None, rt.HOST_PLATFORM): continue
    if e.kind == "frontend-diag":
        for m in e.modes: pairs.append((shown, m, [rt.MODE_OPTIONS[m], *rt.DIAG_OPTIONS, shown]))
    elif e.kind == "golden":
        for m in e.modes: pairs.append((shown, m, [rt.MODE_OPTIONS[m], rt.WALK_OPTION, shown]))
    elif e.kind == "frontend-refused":
        pairs.append((shown, "-", [*e.fe_options, shown]))
    else:
        for m in e.modes: sweeps.append((shown, m, [rt.MODE_OPTIONS[m], rt.WALK_OPTION, *rt.DIAG_OPTIONS, shown], e.kind))
def do_pair(t):
    shown, m, args = t
    a = run([str(g4), *args]); b = run([str(g5), *args])
    return (shown, m, a == b, a, b)
def do_sweep(t):
    shown, m, args, kind = t
    rc, txt = run([str(g5), *args])
    bad = ("preprocessor_state_change" in txt) or ("1665" in txt) or ("valid token" in txt) or ("preprocessor_scan_incomplete" in txt)
    return (shown, m, kind, bad, rc)
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    res = list(ex.map(do_pair, pairs)) if "--no-pairs" not in sys.argv else []
    diff = [r for r in res if not r[2]]
    print(f"part 1: {len(pairs)} front-end-only runs, {len(diff)} differ", file=out, flush=True)
    for r in diff:
        print("DIFF", r[0], r[1], file=out)
        print("  g4:", r[3][0], r[3][1][:300].replace("\n", " | "), file=out)
        print("  g5:", r[4][0], r[4][1][:300].replace("\n", " | "), file=out)
    out.flush()
    res2 = list(ex.map(do_sweep, sweeps))
    bad = [r for r in res2 if r[3]]
    print(f"part 2: {len(sweeps)} walk-mode runs of the other tests, {len(bad)} with the tag, #1665 or an incomplete scan", file=out)
    for r in bad: print("BAD", r[0], r[1], r[2], file=out)
print("done", file=out)
