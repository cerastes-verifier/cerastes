#!/usr/bin/env python3
"""errs.py <vpr> <base.map> : Silicon's errors of <vpr>.out as `category @ L<C line>  <message head>  [vpr line -> base line]`, through <vpr>.origin (if present)."""
import re, sys, os
vpr, mp = sys.argv[1], sys.argv[2]
origin = [int(x) for x in open(vpr + ".origin").read().split("\n")] if os.path.exists(vpr + ".origin") else None
rows = {}
for l in open(mp):
    p = l.rstrip("\n").split("\t")
    rows.setdefault(int(p[0]), p)
out = open(vpr + ".out").read()
t = open(vpr + ".time").read().strip() if os.path.exists(vpr + ".time") else ""
errs = re.findall(r"^\s*\[\d+\] (.*?) \(.*?@(\d+)\.\d+", out, re.M)
if not errs:
    last = [x for x in out.strip().split("\n") if x.strip()][-1:] or [""]
    print(f"  no error: {last[0][:110]}   ({t})")
seen = []
for msg, ln in errs:
    ln = int(ln); base = origin[ln - 1] if origin else ln
    r = rows.get(base)
    key = (r[2], r[4], r[6]) if r else None
    dup = " (same text: printed once)" if key in seen else ""
    seen.append(key)
    if r: print(f"  {r[2]} @ L{r[4]}  {r[6][:95]}{dup}  [vpr {ln} -> base {base}]")
    else: print(f"  UNMAPPED vpr {ln} -> base {base}: {msg[:100]}")
if errs: print(f"  ({len(errs)} Silicon error(s); {t})")
