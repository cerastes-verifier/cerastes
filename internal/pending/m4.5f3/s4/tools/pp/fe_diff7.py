#!/usr/bin/env python3
"""Round 7 front-end sweep (from fe_diff6.py, which compared two frozen builds each time).
usage (from the worktree root):
  fe_diff7.py capture <bin-dir> <out.json> <jobs>
  fe_diff7.py compare <bin-dir> <base.json> <outfile> <jobs>
Part 1: every front-end-only test (frontend-diag, golden (walk), frontend-refused): output and exit status.
Part 2: every other test (verified, error, rejected, frontend-ok), every mode, walk mode: output and exit status; flagged when the
        output holds preprocessor_state_change, #1665 ('valid token') or preprocessor_scan_incomplete.
capture stores (exit, sha256 of the output, flag, first 300 characters) per run; compare reruns each and lists the runs that differ.
<bin-dir>/cerastes-fe.sh is the wrapper.  No run_tests runner is started."""
import sys, subprocess, concurrent.futures, hashlib, json
sys.path.insert(0, "scripts")
import run_tests as rt
root = rt.ROOT
mode, bindir = sys.argv[1], sys.argv[2]
wrapper = str(root / bindir / "cerastes-fe.sh") if not bindir.startswith("/") else bindir + "/cerastes-fe.sh"
sel = rt.discover(["tests", "doc/modules/ROOT/examples"])

def run(args):
    p = subprocess.run([wrapper, *args], cwd=root, capture_output=True, text=True, errors="replace", timeout=900)
    txt = p.stdout + "\n--\n" + p.stderr
    bad = ("preprocessor_state_change" in txt) or ("1665" in txt) or ("valid token" in txt) or ("preprocessor_scan_incomplete" in txt)
    return p.returncode, hashlib.sha256(txt.encode()).hexdigest(), bad, txt[:300].replace("\n", " | ")

jobsets = []
for f in sel.tests:
    e = rt.read_header(f)
    if isinstance(e, rt.HeaderError):
        continue
    shown = rt.rel(f)
    if e.platform not in (None, rt.HOST_PLATFORM):
        continue
    if e.kind == "frontend-diag":
        for m in e.modes:
            jobsets.append((1, shown, m, [rt.MODE_OPTIONS[m], *rt.DIAG_OPTIONS, shown]))
    elif e.kind == "golden":
        for m in e.modes:
            jobsets.append((1, shown, m, [rt.MODE_OPTIONS[m], rt.WALK_OPTION, shown]))
    elif e.kind == "frontend-refused":
        jobsets.append((1, shown, "-", [*e.fe_options, shown]))
    else:
        for m in e.modes:
            jobsets.append((2, shown, m, [rt.MODE_OPTIONS[m], rt.WALK_OPTION, *rt.DIAG_OPTIONS, shown]))
jobs = int(sys.argv[-1])
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    res = list(ex.map(lambda j: run(j[3]), jobsets))
rec = {f"{j[0]}|{j[1]}|{j[2]}": r for j, r in zip(jobsets, res)}
if mode == "capture":
    json.dump(rec, open(sys.argv[3], "w"))
    p1 = sum(1 for j in jobsets if j[0] == 1); p2 = len(jobsets) - p1
    print(f"captured part 1: {p1} runs; part 2: {p2} runs; flagged {sum(1 for r in res if r[2])}")
else:
    base = json.load(open(sys.argv[3]))
    out = open(sys.argv[4], "w")
    p1 = [k for k in rec if k.startswith("1|")]; p2 = [k for k in rec if k.startswith("2|")]
    d1 = [k for k in p1 if k in base and (rec[k][0], rec[k][1]) != (base[k][0], base[k][1])]
    d2 = [k for k in p2 if k in base and (rec[k][0], rec[k][1]) != (base[k][0], base[k][1])]
    print(f"part 1: {len(p1)} front-end-only runs, {len(d1)} differ", file=out)
    for k in d1:
        print("DIFF", k, "\n  base:", base[k][0], base[k][3], "\n  new: ", rec[k][0], rec[k][3], file=out)
    print(f"part 2: {len(p2)} walk-mode runs of the other tests, {len(d2)} differ; flagged now {sum(1 for k in p2 if rec[k][2])}, flagged in base {sum(1 for k in p2 if k in base and base[k][2])}", file=out)
    for k in d2:
        print("DIFF", k, "\n  base:", base[k][0], base[k][3], "\n  new: ", rec[k][0], rec[k][3], file=out)
    print("not in base:", [k for k in rec if k not in base], "not in new:", [k for k in base if k not in rec], file=out)
    print("done", file=out)
