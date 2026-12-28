#!/usr/bin/env python3
"""For each C++-mode test with includes: the include closure (its text and the quoted local headers), the class of
library header reached, and whether the test is new or changed since 9ee8ac2ba2 (itself or a header it includes)."""
import re, sys, collections
from pathlib import Path
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library")
A = W / "build/cxx-library/s1/il-analyst"
changed = {}
for line in (A / "changed.tsv").read_text().splitlines():
    p = line.split("\t")
    changed[p[-1]] = p[0]
LINE = re.compile(r'^\s*(?:#|%:)\s*include(?:_next)?\s*(<[^>]+>|"[^"]+")', re.M)
STDCXX_WRAP = set("complex.h fenv.h math.h stdatomic.h stdbit.h stdckdint.h stdlib.h tgmath.h cxxabi.h".split())
def closure(f, seen):
    """(set of angle names, set of local files)"""
    angles, locs = set(), set()
    text = f.read_text(errors="replace")
    for m in LINE.finditer(text):
        tok = m.group(1)
        name = tok[1:-1]
        if tok[0] == "<":
            angles.add(name)
        else:
            g = (f.parent / name)
            if not g.is_file():
                g = W / "include" / name
            if g.is_file():
                g = g.resolve()
                if g not in seen:
                    seen.add(g); locs.add(g)
                    a, l = closure(g, seen); angles |= a; locs |= l
            else:
                angles.add(name)
    return angles, locs
rows = []
for line in (A / "cxx-tests.tsv").read_text().splitlines():
    r, kind, inc, host = line.split("\t")
    if kind == "BADHEADER" or inc == "none" or host != "host":
        continue
    f = W / r
    angles, locs = closure(f, set())
    angles.discard("cerastes.h"); angles.discard("cerastes_run.h")
    cxx = sorted(n for n in angles if "." not in n and not n.startswith("vlibc/"))
    wrap = sorted(n for n in angles if n.split("/")[-1] in STDCXX_WRAP or n == "cerastes_nothing")
    cls = "cxxlib" if cxx else ("wrapped-C" if wrap else ("other-C" if angles else "local-only"))
    st = changed.get(r, "")
    if not st:
        for g in locs:
            gr = str(g.relative_to(W)) if str(g).startswith(str(W)) else str(g)
            if gr in changed:
                st = "h:" + changed[gr]; break
    rows.append((r, kind, cls, st, ",".join(cxx), ",".join(wrap)))
(A / "includes.tsv").write_text("".join("\t".join(x) + "\n" for x in rows))
print(len(rows), "tests with includes")
c = collections.Counter((x[1], x[2], x[0].rsplit(".",1)[1]) for x in rows)
for k, v in sorted(c.items()): print(k, v)
ch = [x for x in rows if x[3]]
print("new/changed since 9ee8ac2ba2:", len(ch), collections.Counter((x[3], x[2]) for x in ch))
(A / "new-or-changed.tsv").write_text("".join("\t".join(x) + "\n" for x in ch))
(A / "cxxlib-tests.tsv").write_text("".join("\t".join(x) + "\n" for x in rows if x[2] == "cxxlib"))
