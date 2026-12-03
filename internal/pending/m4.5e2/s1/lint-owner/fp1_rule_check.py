import re, sys, collections
from pathlib import Path
CL = re.compile(r", or (?:`[^`]*`|the pointer) may be one past the end of its object$")
M = re.compile(r"^(reads|writes) `([^`]*)` without owning it: the object it points to may have ended")
c = collections.Counter()
ex = {}
for m in Path(sys.argv[1]).rglob("*.vpr.map"):
    for ln in m.read_text().split("\n"):
        f = ln.split("\t")
        if len(f) < 7 or f[2] != "permission":
            continue
        mm = M.match(f[6])
        if not mm:
            continue
        place = mm.group(2)
        has = bool(CL.search(f[6]))
        if re.fullmatch(r"[A-Za-z_]\w*(\[[^\]]*\]|\.\w+)*", place):
            shape = "named-root (a, s.n, gq[1].y, t.v[0].n)"
        elif re.fullmatch(r"[A-Za-z_]\w*->\w+(\[[^\]]*\]|\.\w+|->\w+)*\[[^\]]*\]", place) or re.fullmatch(r"[A-Za-z_]\w*->\w+(\.\w+)*\[[^\]]*\](\[[^\]]*\]|\.\w+)*", place):
            shape = "pointer->member ... [i] (ends in an element)"
        elif re.fullmatch(r"\*[A-Za-z_]\w*", place):
            shape = "*p"
        elif re.fullmatch(r"[A-Za-z_]\w*->\w+(\.\w+)*", place):
            shape = "p->m (no element)"
        else:
            shape = "other"
        c[(shape, has)] += 1
        ex.setdefault((shape, has), place)
for k in sorted(c):
    print(k, c[k], ex[k])
