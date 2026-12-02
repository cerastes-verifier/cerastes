#!/usr/bin/env python3
"""LW audit: the stripped comparison, written independently of stripcmp.py.  usage: strip.py <base dir> <new dir>
Every .vpr/.map pair under <base>: .map byte-equal?  .vpr equal?  else equal after removing ` // cerastes:struct-types ...` from lines that start with `method `?
Reports counts, every file that differs otherwise, every witness on a non-`method` line, files only on one side, and witness statistics."""
import os, re, sys, collections
base, new = sys.argv[1], sys.argv[2]
W = re.compile(r" // cerastes:struct-types .*$")
def files(root):
    out = set()
    for d, _ds, fs in os.walk(root):
        for f in fs:
            if f.endswith(".vpr") or f.endswith(".vpr.map"):
                out.add(os.path.relpath(os.path.join(d, f), root))
    return out
b, n = files(base), files(new)
c = collections.Counter(); bad = []; offhead = []; heads = collections.Counter()
for f in sorted(b & n):
    x = open(os.path.join(base, f), "rb").read(); y = open(os.path.join(new, f), "rb").read()
    if f.endswith(".map"):
        c["map equal" if x == y else "MAP DIFFERS"] += 1
        if x != y: bad.append(f)
        continue
    if x == y:
        c["vpr equal"] += 1
    else:
        ys = y.decode().split("\n"); xs = x.decode().split("\n")
        strip = []
        for l in ys:
            if "cerastes:struct-types" in l:
                if not l.startswith("method "):
                    offhead.append((f, l[:120]))
                heads[l.split("(")[0].split()[1].split("__")[0][:3]] += 1
            strip.append(W.sub("", l) if l.startswith("method ") else l)
        if strip == xs:
            c["vpr differs by the witness only"] += 1
        else:
            c["VPR DIFFERS OTHERWISE"] += 1; bad.append(f)
for f in sorted(n - b):
    c["only in new"] += 1
for f in sorted(b - n):
    c["MISSING in new"] += 1; bad.append(f)
for k, v in sorted(c.items()): print(f"{k}: {v}")
print("witness on a non-method line:", len(offhead), offhead[:5])
print("heads by prefix:", dict(heads))
print("bad:", bad[:20])
print("only in new:", sorted(n - b)[:40])
