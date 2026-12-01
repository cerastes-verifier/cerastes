#!/usr/bin/env python3
"""usage: classify_gone.py <GONE file> ... : for every `path:line: message` line (a problem refused before and clean now) read the Viper line
and say whether it stands at a guard, an amount or a kept-flag site (heuristic on the text), else `other` with the message's first words."""
import re, sys, collections
cache = {}
def vline(path, n):
    if path not in cache:
        try:
            cache[path] = open(path, errors="replace").read().split("\n")
        except OSError:
            cache[path] = []
    L = cache[path]
    return L[n - 1] if 0 < n <= len(L) else ""
def site(t):
    if re.search(r"old\[|\bold\(|\bds_|\bd_[A-Za-z]", t) and ("old[" in t or "old(" in t):
        return "kept-flag"
    if re.search(r"\bamt_\d+|perm\(|\bPerm\b|write|none <|< write|wildcard|/ [0-9]", t):
        return "amount"
    if re.search(r"offset_of\([^()]*\) < len\(block_of|!= null\) && \(offset_of|==> *\(*len\(member|\) ==> \(\(len\(", t):
        return "guard"
    return "other"
tot = collections.Counter()
ex = {}
for f in sys.argv[1:]:
    for line in open(f, errors="replace"):
        m = re.match(r"(.*\.vpr):([0-9]+): (.*)", line.rstrip("\n"))
        if not m:
            continue
        t = vline(m.group(1), int(m.group(2)))
        k = site(t)
        key = (k, re.sub(r"[`0-9]+", "", m.group(3))[:70])
        tot[key] += 1
        ex.setdefault(key, (m.group(1), m.group(2), t.strip()[:150]))
for (k, msg), n in sorted(tot.items(), key=lambda x: (x[0][0], -x[1])):
    p, l, t = ex[(k, msg)]
    print(f"{k:9} {n:5}  {msg} | e.g. {p.split('/')[-1]}:{l}: {t}")
print("TOTAL", sum(tot.values()), dict(collections.Counter(k for (k, _m), n in tot.items() for _ in range(n))))
