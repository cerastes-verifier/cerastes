#!/usr/bin/env python3
"""probes_cmp.py: base against tip for S/step0/{base,tip}/probes.  Classes of the verify run: ACCEPTED (Silicon hook
reached), or exit + (tag, line).  Writes S/step0/probes.tsv: class <tab> file-key <tab> base <tab> tip."""
import collections
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cmp0  # noqa: E402

S = cmp0.S
D = re.compile(r'^"(?P<f>[^"]+)", line (?P<l>\d+)(?: \(col\. \d+\))?: (?P<s>error|warning|catastrophic error)(?: #(?P<t>[A-Za-z0-9_-]+))?', re.M)


def verdict(text):
    m = re.search(r"^# exit (\S+)$", text, re.M)
    ex = m.group(1) if m else "-"
    if "Silicon did not finish within 0 seconds" in text:
        return "ACCEPTED", ex, []
    errs = [f"{x['t'] or '-'}@{Path(x['f']).name}:L{x['l']}" for x in D.finditer(text) if x["s"] != "warning"]
    if not errs:
        first = next((ln for ln in text.split("---stderr---")[-1].split("\n") if ln.strip()), "")
        errs = [re.sub(r"\s+", " ", first)[:120]]
    return "exit " + ex, ex, errs


def main():
    rows = []
    a, b = S / "step0/base/probes", S / "step0/tip/probes"
    partial = "--partial" in sys.argv
    for p in sorted(a.glob("v__*")):
        q = b / p.name
        if not q.exists():
            if not partial:
                rows.append(("missing-tip", p.name, "", ""))
            continue
        x, y = (cmp0.norm(f.read_bytes()).decode("utf-8", "replace") for f in (p, q))
        vx, vy = verdict(x), verdict(y)
        same_text = cmp0.flat(x.split("\n", 1)[1].encode()) == cmp0.flat(y.split("\n", 1)[1].encode())
        if same_text:
            cls = "same"
        elif (vx[0], sorted(vx[2])) == (vy[0], sorted(vy[2])):
            cls = "text"
        elif vy[0] == "ACCEPTED":
            cls = "NEWLY-ACCEPTED"
        elif vx[0] == "ACCEPTED":
            cls = "newly-refused"
        elif vx[0] != vy[0]:
            cls = "exit"
        else:
            cls = "diag"
        sx = vx[0] + " " + "; ".join(vx[2])
        sy = vy[0] + " " + "; ".join(vy[2])
        rows.append((cls, p.name[3:], sx, sy))
    out = S / "step0/probes.tsv"
    out.write_text("".join("\t".join(r) + "\n" for r in rows))
    print("verify:", dict(collections.Counter(r[0] for r in rows)))
    w = collections.Counter()
    wl = []
    for p in sorted(a.glob("w__*")):
        q = b / p.name
        if not q.exists():
            continue
        x, y = (cmp0.flat(f.read_bytes().split(b"\n", 1)[1]) for f in (p, q))
        if x == y:
            w["same"] += 1
        else:
            w["differ"] += 1
            wl.append(p.name[3:])
    (S / "step0/probes-walk.txt").write_text("".join(n + "\n" for n in wl))
    print("walk:", dict(w))


main()
