#!/usr/bin/env python3
"""usage: peek.py <pair file stem> : counts and samples of the evaluation records"""
import collections, pickle, sys
from common import *

R = pickle.load(open(WORK / f"eval-{sys.argv[1]}.pickle", "rb"))


def klass(r):
    if r["note"] == "same-closure":
        return "same-closure-skipped"
    xf, xc = r["xf"], r["xc"]
    if isinstance(xf, tuple) or isinstance(xc, tuple):
        return "xerr"
    if r["ct"] is None:
        return ("fn-" if r["fn"] else "obj-") + ("same" if xf == xc else "textdiff") + "-noeval"
    t = r["ft"] == "ok"
    v = r["fv"]
    if t and v == "ok":
        return "agree-tv" + ("" if xf == xc else "-textdiff")
    if t and v is None:
        return "agree-t-noval" + ("" if xf == xc else "-textdiff")
    return "DIFF" + ("-T" if not t else "") + ("-V" if v not in (None, "ok") else "") + ("" if xf == xc else "-textdiff")


C = collections.defaultdict(list)
for r in R:
    C[klass(r)].append(r)
for k in sorted(C):
    print(k, len(C[k]))
want = sys.argv[2:] or [k for k in C if k.startswith("DIFF") or k == "xerr" or "textdiff" in k and "agree" not in k]
for k in want:
    print("=====", k, len(C[k]))
    for r in C[k][:int(__import__('os').environ.get('N', '25'))]:
        print(f"  {r['name']} @{r['unit']} n={len(r['units'])} xf={str(r['xf'])[:70]!r} xc={str(r['xc'])[:70]!r} ct={r['ct']} cv={str(r['cv'])[:40]} ft={str(r['ft'])[:60]} fv={str(r['fv'])[:60]}")
