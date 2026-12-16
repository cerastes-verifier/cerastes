#!/usr/bin/env python3
"""Run every fixture (one Silicon at a time, via run.sh), record verdict and wall time, patch the `// expect:` lines.
usage: finalize.py [--patch-only] [names...]"""
import json
import os
import re
import subprocess
import sys
import time

D = os.path.dirname(os.path.abspath(__file__))
FX = os.path.join(D, "fixtures")
RES = os.path.join(D, "results.json")


def category(msg):
    if msg.startswith("Postcondition"):
        return "postcondition:" + ("insufficient.permission" if "insufficient permission" in msg else "assertion.false")
    if msg.startswith("Loop invariant"):
        kind = "invariant-entry" if "on entry" in msg else "invariant-preserved"
        return kind + ":" + ("insufficient.permission" if "insufficient permission" in msg.split("Assertion")[0] else "assertion.false")
    if msg.startswith("Assert might fail"):
        return "assert:" + ("insufficient.permission" if "insufficient permission" in msg else "assertion.false")
    if msg.startswith("Contract might not be well-formed"):
        return "wellformedness:insufficient.permission"
    return "assert"


def run(name):
    path = os.path.join(FX, name)
    t0 = time.time()
    p = subprocess.run([os.path.join(D, "run.sh"), path], capture_output=True, text=True, env={**os.environ, "NERR": "40", "TMO": "400"})
    wall = time.time() - t0
    out = open(path[:-4] + ".out").read()
    errs = []
    for m in re.finditer(r"^\s*\[(\d+)\] (.*?) \((?:[^()@]*)@(\d+)\.(\d+)--", out, re.M):
        errs.append((int(m.group(3)), category(m.group(2))))
    # the message may contain parentheses: take the last (file@L.c--...) group on the line instead
    errs = []
    for line in out.splitlines():
        m = re.match(r"^\s*\[(\d+)\] (.*) \([^()]*@(\d+)\.\d+--\d+\.\d+\)\s*$", line)
        if m:
            errs.append((int(m.group(3)), category(m.group(2))))
    ok = "Silicon finished verification successfully" in out
    return {"name": name, "ok": ok, "errors": errs, "wall": round(wall, 1), "rc": p.returncode}


def patch(name, r):
    path = os.path.join(FX, name)
    lines = open(path).read().split("\n")
    assert lines[0].startswith("// expect:")
    n = max(1, len(r["errors"]))
    if r["ok"]:
        exp = ["// expect: verified"]
    else:
        exp = [f"// expect: error {cat} @ L{l + n - 1}" for l, cat in r["errors"]]
        if not exp:
            exp = ["// expect: error assert"]
    open(path, "w").write("\n".join(exp + lines[1:]))


if __name__ == "__main__":
    args = sys.argv[1:]
    patch_only = "--patch-only" in args
    names = [a for a in args if not a.startswith("--")] or sorted(f for f in os.listdir(FX) if f.endswith(".vpr"))
    res = json.load(open(RES)) if os.path.exists(RES) else {}
    for nme in names:
        if not patch_only:
            res[nme] = run(nme)
            json.dump(res, open(RES, "w"), indent=1)
            print(nme, res[nme]["ok"], res[nme]["wall"], res[nme]["errors"][:3], flush=True)
    if patch_only or "--patch" in args:
        for nme in names:
            patch(nme, res[nme])
