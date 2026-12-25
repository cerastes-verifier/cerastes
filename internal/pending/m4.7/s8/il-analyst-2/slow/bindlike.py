#!/usr/bin/env python3
"""bindlike.py in.vpr out.vpr: in every method, write a call's lent amount `perm(C) / 2` as the lowering's bind() would: a `Perm` local declared at the
method's head, assigned before the first row that names it, and named by the four amount rows and the call.  Also copies the .map (line numbers then differ: lint structure only)."""
import sys, re, shutil
src, out = sys.argv[1:3]
t = open(src).read().split("\n")
res, i, total = [], 0, 0
while i < len(t):
    if not (t[i].startswith("method ")):
        res.append(t[i]); i += 1; continue
    head = []
    while i < len(t) and t[i] != "{" and not (t[i] == "" or (i + 1 < len(t) and t[i].startswith("domain "))):
        head.append(t[i]); i += 1
    res += head
    if i >= len(t) or t[i] != "{":
        continue
    j = next(k for k in range(i, len(t)) if t[k] == "}")
    body = t[i + 1:j]
    decl, k = [], 0
    n = 0
    while n < len(body):
        m = re.match(r"(\s*)(?:\w+ := )?\w+\(.*perm\((lvloc\(.*\)\.lv)\) / 2\)$", body[n])
        if m:
            ind, cell = m.group(1), m.group(2)
            amt = "perm(%s) / 2" % cell
            first = next(q for q in range(max(0, n - 40), n + 1) if body[q].strip() == "assert none < (%s)" % amt)
            k += 1; total += 1
            name = "amt__%d" % k
            seg = [l.replace("(%s)" % amt, name).replace(amt, name) for l in body[first:n + 1]]
            body[first:n + 1] = [ind + name + " := " + amt] + seg
            decl.append("  var %s: Perm" % name)
            n += 1
        n += 1
    res += ["{"] + decl + body
    i = j
open(out, "w").write("\n".join(res))
print(total, "amounts bound")
