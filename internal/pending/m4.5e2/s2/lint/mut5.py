#!/usr/bin/env python3
"""Probe (read and measure only): mutate S52 fixtures in memory and report whether the unchanged lint's verdict changes.
usage: mut5.py <lint scripts dir> <fixture dir>"""
import importlib.util, re, sys
from pathlib import Path
spec = importlib.util.spec_from_file_location("lv", str(Path(sys.argv[1]) / "lint_viper.py"))
sys.path.insert(0, sys.argv[1])
lv = importlib.util.module_from_spec(spec); sys.modules["lv"] = lv; spec.loader.exec_module(lv)
IDS = {"assert": "assert.failed", "requires": "not.wellformed", "ensures": "postcondition.violated",
       "invariant": "invariant.not.established", "decreases": "termination.failed"}
NOISE = ("has no `decreases` clause", "`wildcard`: an amount Silicon chooses", "the flag of an array element is written through a `Ref` temporary")
def judge(text):
    first = lv.lint_vpr(text, "", "m", "m")
    entries = []
    for pr in first:
        m = re.search(r":(\d+): `([^`]+)` line has no entry in the position map", pr)
        if m:
            ln, kind = int(m.group(1)), m.group(2)
            eid = "call.precondition" if kind.startswith("call of ") else IDS[kind]
            entries.append(f"{ln}\t{eid}\tinternal\tx.c\t1\t1\tfixture")
    mp = "\n".join(entries) + "\n"
    probs = lv.lint_vpr(text, mp, "m", "m")
    fix = set()
    for pr in probs:
        m = re.search(r"map entry \(`m:(\d+)`\) has no expected reason", pr)
        if m: fix.add(int(m.group(1)))
    if fix:
        lines = mp.split("\n")
        for n in fix:
            parts = lines[n - 1].split("\t"); parts[1] = "assert.failed[insufficient.permission]"; lines[n - 1] = "\t".join(parts)
        mp = "\n".join(lines); probs = lv.lint_vpr(text, mp, "m", "m")
    return [p for p in probs if not any(x in p for x in NOISE)]
def mutate(lines, ln, fn):
    out = list(lines); new = fn(out[ln - 1])
    if new == out[ln - 1]: raise SystemExit(f"mutation did not change line {ln}")
    out[ln - 1] = new; return "\n".join(out) + "\n"
d = Path(sys.argv[2])
def run(fixture, label, ln, fn):
    lines = (d / fixture).read_text().splitlines()
    base = set(judge("\n".join(lines) + "\n"))
    mut = judge(mutate(lines, ln, fn))
    new = [p for p in mut if p not in base]
    print(f"{fixture} L{ln} [{label}]: base {len(base)} problems, mutant {len(mut)}, NEW {len(new)}" + ("  <- CLEAN (not noticed)" if not new else ""))
    for p in new[:2]: print("     ", p[:260])
def find(fixture, pat, nth=0):
    ls = (d / fixture).read_text().splitlines()
    hits = [i for i, l in enumerate(ls, 1) if re.search(pat, l)]
    return hits[nth]
def drop(l): return re.match(r"\s*", l).group(0) + "// dropped"
E=sys.argv  # placeholder
