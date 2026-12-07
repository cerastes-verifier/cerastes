#!/usr/bin/env python3
"""Judge .vpr fixtures with run_tests.py's own functions (parse_header, run_silicon, classify), without running its main.
Usage (after `. build/env.sh`, from the worktree root): python3 build/m4.5f2/s1/s57/harness_check.py [-p N] file.vpr ...
The number of Silicon provers per run is capped at N (default 3: the il-analyst's share of the machine); every other part of the command is silicon_command's."""
import importlib.util, os, sys, time, re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
spec = importlib.util.spec_from_file_location("run_tests", ROOT / "scripts" / "run_tests.py")
rt = importlib.util.module_from_spec(spec)
sys.modules["run_tests"] = rt
spec.loader.exec_module(rt)

args = sys.argv[1:]
cap = 3
if args[:1] == ["-p"]:
    cap = int(args[1])
    args = args[2:]
rt.SILICON_PROVER_CAP = cap
env = dict(os.environ)
WARN = re.compile(r"Could not resolve expression.*during the axiomatisation of function (\S+?)\.")
for a in args:
    p = Path(a).resolve()
    text = p.read_text()
    exp = rt.parse_header(text, ".vpr")
    t0 = time.time()
    outs = rt.run_silicon(p, exp, env)
    dt = time.time() - t0
    o = outs[0]
    warns = WARN.findall(o.output)
    status = "PASS" if not o.problems else "FAIL"
    print(f"{status} {p.name} {dt:.1f}s warnings={warns}")
    for pr in o.problems:
        print("   problem:", pr)
    if status == "FAIL" or os.environ.get("S57_SHOW"):
        for line in o.output.splitlines()[:30]:
            print("   |", line[:400])
