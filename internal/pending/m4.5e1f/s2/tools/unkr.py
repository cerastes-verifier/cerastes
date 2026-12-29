#!/usr/bin/env python3
"""unkr.py <new tree> <base tree> [--comments-differ]: the inverse of record 0081 item 6 (loops), text and map.
In every .vpr that differs: removes `var kb__n`, `kb__n := t`, a loop's least statements (those whose lm stands in a kr_ binding or
in a heap part's `(none < lm) ? lm : perm(first)`), `var kr_i__l`, its one binding and the row `assert none < kr` (with an
`if (g) { }` that holds nothing else); puts the binding's last operand back for kr and `perm(first)` for the heap part's choice;
renumbers lm__/lw*__ of what is left in order.  The map: the removed row's entry (category permission, "this loop begins
without the permission to ...") is dropped, every other line renumbered (invcommon.restore_map).  Anything else that differs is a
failure.  --comments-differ: the `//` header lines of a self-test case are compared apart (its expectations and wording may move)."""
import re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import invcommon as ic
KR = re.compile(r"\s*(kr_\d+__\d+) := (?:\(\((.*) && \(.* > 0\)\)|\(\(?.* > 0\)?) && \(\(\((lm__\d+) < (lm__\d+)\) \? \3 : \4\) < (\S+)\)\) \? \(\(\3 < \4\) \? \3 : \4\) : \5$")
HP = re.compile(r"^(\s*k[av]\w* := )\(none < (lm__\d+)\) \? \2 : (perm\(.*\))$")
def inverse(lines):
    out, origin, dropped = [], [], set()
    starts = [i for i, l in enumerate(lines) if l.startswith("method ")] + [len(lines)]
    def method(a, b):
        L = lines[a:b]; kr = {}; dead = set()
        for l in L:
            m = KR.match(l)
            if m:
                if m[1] in kr: raise ic.Refused("kr bound twice")
                kr[m[1]] = m[5]; dead |= {m[3], m[4]}
            elif re.match(r"\s*kr_\d+__\d+ :=", l): raise ic.Refused("a kr binding of another form: " + l.strip()[:160])
            h = HP.match(l)
            if h: dead.add(h[2])
        dn = {d.split("__")[1] for d in dead}; order = {}; i = 0; keep = []
        while i < len(L):
            l = L[i]; v = re.match(r"\s*var (lm|lw|lwj|lwl)__(\d+): ", l)
            if re.match(r"\s*var (kb__\d+: (Int|Ref)|kr_\d+__\d+: Perm)$", l) or re.match(r"\s*(kb__\d+|kr_\d+__\d+) := ", l) or (v and v[2] in dn) \
               or (l.lstrip().startswith("inhale ") and any(f"(lm__{n} <= perm(" in l for n in dn)): i += 1; continue
            if re.match(r"\s*assert none < kr_\d+__\d+$", l): dropped.add(a + i + 1); i += 1; continue
            if re.match(r"\s*if \(.*\) \{$", l) and re.match(r"\s*assert none < kr_\d+__\d+$", L[i+1]) and L[i+2].strip() == "}": dropped.add(a + i + 2); i += 3; continue
            l = HP.sub(r"\1\3", l); l = re.sub(r"\bkr_\d+__\d+\b", lambda x: kr[x[0]], l)
            l = re.sub(r"\b(lm|lw|lwj|lwl)__(\d+)\b", lambda x: f"{x[1]}__{order.setdefault(x[2], len(order))}", l)
            keep.append((l, a + i + 1)); i += 1
        return keep
    for l, o in [(lines[i], i + 1) for i in range(starts[0])]: out.append(l); origin.append(o)
    for a, b in zip(starts, starts[1:]):
        for l, o in method(a, b): out.append(l); origin.append(o)
    return out, origin, dropped
new, base = Path(sys.argv[1]), Path(sys.argv[2]); free = "--comments-differ" in sys.argv
A, B = ic.walk(new), ic.walk(base); same = 0; ok = []; bad = []
body = lambda ls: [l for l in ls if not l.startswith("//")] if free else ls
for r in sorted(x for x in A & B if x.endswith(".vpr")):
    m = r + ".map"; nv, bv = (ic.norm((t / r).read_text()).split("\n") for t in (new, base))
    nm, bm = ((ic.norm((t / m).read_text()).split("\n") if m in s else None) for t, s in ((new, A), (base, B)))
    if nv == bv and nm == bm: same += 1; continue
    try:
        o, org, dr = inverse(nv)
        if body(o) != body(bv):
            k = next((i for i, (x, y) in enumerate(zip(body(o), body(bv))) if x != y), -1); raise ic.Refused(f"text differs: {body(o)[k][:140]!r} / {body(bv)[k][:140]!r}")
        if nm is not None:
            rows = []
            for row in nm:
                n = row.split("\t")[0]
                if n.isdigit() and int(n) in dr:
                    if "\tpermission\t" not in row or "this loop begins without the permission to" not in row: raise ic.Refused("a dropped row of another kind")
                    continue
                rows.append(row)
            if free:  # the header may have another length: only the order and content of the rows
                strip = lambda rs: [x.split("\t", 1)[1] for x in rs if x]
                if strip(rows) != strip(bm): raise ic.Refused("map rows differ")
            else:
                # rows of one line and of merged lines keep the new file's order: compared as the base orders them, line by line
                key = lambda rs: sorted(rs)
                if key(ic.restore_map(rows, org)) != key(bm): raise ic.Refused("map differs")
        ok.append(r)
    except ic.Refused as e: bad.append((r, str(e)))
print(f"{same + len(ok) + len(bad)} programs in both trees (maps with them): identical {same}, restored {len(ok)}, failed {len(bad)}; only new {sum(x.endswith('.vpr') for x in A - B)}, only base {sum(x.endswith('.vpr') for x in B - A)}")
for r in ok: print("  restored", r)
for r, e in bad: print("  FAIL", r, e)
sys.exit(1 if bad else 0)
