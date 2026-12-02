#!/usr/bin/env python3
"""match_fixtures.py (lane lint, cwd = lane root): for every fixture named in build/e1e2f-lint-ref/td.0.NEW, find the byte-equal file(s) of build/e1e2f-base/{regen,vir}
and, for a vir match, the il02 counterpart (same name) with the witness comment; check that stripping the witness gives the fixture back.  Prints one line per fixture."""
import hashlib, re, sys
from pathlib import Path
need = sorted({l.split(":")[0] for l in open("build/e1e2f-lint-ref/td.0.NEW") if l.strip()})
def sha(p): return hashlib.sha1(Path(p).read_bytes()).hexdigest()
idx = {}
for root in ("build/e1e2f-base/vir", "build/e1e2f-base/regen"):
    for p in Path(root).rglob("*.vpr"):
        idx.setdefault(sha(p), []).append(str(p))
WIT = re.compile(r" ?// cerastes:struct-types[^\n]*")
for f in need:
    h = sha(f)
    ms = idx.get(h, [])
    out = []
    for m in ms:
        if "/vir/" in m:
            name = Path(m).name
            il = Path("build/e1e2f-il02") / name
            if il.exists():
                stripped = WIT.sub("", il.read_text())
                ok = stripped == Path(f).read_text()
                out.append(f"vir:{name}:il02:{'strip-equal' if ok else 'STRIP-DIFFERS'}:{'witnessed' if 'cerastes:struct-types' in il.read_text() else 'nowitness'}")
            else:
                out.append(f"vir:{name}:no-il02")
        else:
            out.append("regen:" + m.split("regen/")[1])
    print(f, "|", "; ".join(out) if out else "NO MATCH")
