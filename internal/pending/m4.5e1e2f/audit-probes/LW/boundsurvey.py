#!/usr/bin/env python3
"""LW item 6 (c): every row of a method body that ranges over a BOUND LOCAL (a local assigned `loc(member(...), 0)`), by statement keyword and by form
(pointer form `offset_of(t) <= k && k < offset_of(t) + N`, from-0 `0 <= k && k < N`, other), and whether the method head has a witness.  usage: boundsurvey.py <dir>..."""
import os, re, sys, collections
B = re.compile(r"^\s+([A-Za-z_][\w$']*) := loc\(member\(")
c = collections.Counter(); ex = {}
for root in sys.argv[1:]:
    for d, _ds, fs in os.walk(root):
        for f in fs:
            if not f.endswith(".vpr"): continue
            lines = open(os.path.join(d, f)).read().split("\n")
            head = ""; bound = set()
            for i, l in enumerate(lines):
                if l.startswith("method "):
                    head = l; bound = set(); continue
                m = B.match(l)
                if m: bound.add(m.group(1)); continue
                s = l.strip()
                if not bound or not s.startswith(("assert ", "exhale ", "inhale ", "assume ")) or "forall" not in s: continue
                for t in bound:
                    if f"block_of({t})" not in s: continue
                    kw = s.split()[0]
                    form = "pointer" if re.search(rf"offset_of\({re.escape(t)}\) \+ \d+", s) else ("from0" if re.search(r"\(0 <= k\) && \(k < \d+\)", s) else "other")
                    w = "witnessed" if "cerastes:struct-types" in head else "no-witness"
                    key = (kw, form, w); c[key] += 1
                    ex.setdefault(key, (os.path.join(d, f), i + 1, s[:200]))
for k, v in sorted(c.items()): print(v, k, ex[k])
