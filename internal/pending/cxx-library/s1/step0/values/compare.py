#!/usr/bin/env python3
"""The failing rows of each reader of asserts.<lib>.cpp (by the source line of each error), the errors that are not a
failed assertion, and the rows on which the front end and a compiler differ."""
import re, sys
from pathlib import Path
V = Path(__file__).resolve().parent
LIBS = {"libcxx": (["clang.libcxx"], ["fe.libcxx", "verify.base-v1"]), "s16": (["clang.s16", "gxx.s16"], ["fe.s16", "verify.x-s16"]),
        "s15": (["clang.s15", "gxx.s15"], ["fe.s15", "verify.x-s15"]), "s14": (["clang.s14", "gxx.s14"], ["fe.s14", "fe.s14c20"])}
for lib, (comp, fe) in LIBS.items():
    src = (V / f"asserts.{lib}.cpp").read_text().splitlines()
    row_at = {}
    for i, l in enumerate(src, 1):
        m = re.search(r'"R(\d+)"\);$', l)
        if m: row_at[i] = int(m.group(1))
    res = {}
    for r in comp + fe:
        log = (V / f"{r}.log").read_text()
        fails, others = set(), []
        for l in log.splitlines():
            m = re.match(r'(?:"[^"]*asserts\.\w+\.cpp", line (\d+): (?:catastrophic )?error|(?:.*/)?asserts\.\w+\.cpp:(\d+):\d+: (?:fatal )?error)(.*)', l)
            if m:
                line = int(m.group(1) or m.group(2))
                if line in row_at and re.search(r"static.?assert|static_assert", m.group(3)): fails.add(row_at[line])
                else: others.append(l[:200])
            elif re.search(r"\berror\b", l) and not re.match(r"\d+ errors? (generated|detected)", l) and not re.match(r"\s", l):
                others.append(l[:200])
        res[r] = fails
        print(f"{lib:7} {r:16} failing rows {len(fails):3} {sorted(fails)[:12]} other error lines {len(others)}")
        for o in others[:4]: print("        ", o)
    for f in fe:
        for c in comp:
            d = sorted(res[f] ^ res[c])
            if d:
                print(f"{lib:7} {f} differs from {c} on {len(d)} rows: front end alone {sorted(res[f]-res[c])}; {c} alone {sorted(res[c]-res[f])}")
    rows = sorted(set().union(*(res[f] ^ res[c] for f in fe for c in comp)))
    out = (V / f"{lib}.differ.tsv")
    with out.open("w") as o:
        for n in rows:
            text = next(s for i, s in enumerate(src, 1) if row_at.get(i) == n).strip()
            o.write(f"R{n}\t" + "\t".join(f"{k}={'fail' if n in v else 'ok'}" for k, v in res.items()) + f"\t{text}\n")
