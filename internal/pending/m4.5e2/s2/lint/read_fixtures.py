#!/usr/bin/env python3
"""Lint hand-written fixtures (no position map) by giving every check line a synthetic map entry first.
usage: read_fixtures.py <lint scripts dir> <vpr file or dir>...   (run in a lane; reads only)"""
import importlib.util, re, sys
from pathlib import Path

spec = importlib.util.spec_from_file_location("lv", str(Path(sys.argv[1]) / "lint_viper.py"))
sys.path.insert(0, sys.argv[1])
lv = importlib.util.module_from_spec(spec)
sys.modules["lv"] = lv
spec.loader.exec_module(lv)
IDS = {"assert": "assert.failed", "requires": "not.wellformed", "ensures": "postcondition.violated",
       "invariant": "invariant.not.established", "decreases": "termination.failed"}
files = []
for a in [x for x in sys.argv[2:] if not x.startswith("--")]:
    p = Path(a)
    files += sorted(p.glob("*.vpr")) if p.is_dir() else [p]
total = 0
for f in files:
    text = f.read_text()
    first = lv.lint_vpr(text, "", str(f), "synthetic")
    entries = []
    for pr in first:
        m = re.search(r":(\d+): `([^`]+)` line has no entry in the position map", pr)
        if not m:
            continue
        ln, kind = int(m.group(1)), m.group(2)
        eid = "call.precondition" if kind.startswith("call of ") else IDS[kind]
        entries.append(f"{ln}\t{eid}\tinternal\tx.c\t1\t1\tfixture")
    mp = "\n".join(entries) + "\n"
    probs = [p for p in lv.lint_vpr(text, mp, str(f), "synthetic")]
    fix = set()
    for pr in probs:
        m = re.search(r"map entry \(`synthetic:(\d+)`\) has no expected reason", pr)
        if m:
            fix.add(int(m.group(1)))
    if fix:
        lines = mp.split("\n")
        for n in fix:
            parts = lines[n - 1].split("\t")
            parts[1] = "assert.failed[insufficient.permission]"
            lines[n - 1] = "\t".join(parts)
        mp = "\n".join(lines)
        probs = [p for p in lv.lint_vpr(text, mp, str(f), "synthetic")]
    total += len(probs)
    noise = ("has no `decreases` clause", "`wildcard`: an amount Silicon chooses", "the flag of an array element is written through a `Ref` temporary")
    probs = [p for p in probs if not any(x in p for x in noise)] if "--quiet-fixture-noise" in sys.argv[1:] else probs
    print(f"{f.name}: {len(entries)} synthetic entries, {len(probs)} problems")
    for p in probs:
        print("   ", p[:300])
print("TOTAL problems", total, "files", len(files))
