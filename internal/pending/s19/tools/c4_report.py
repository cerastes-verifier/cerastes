#!/usr/bin/env python3
"""c4_report.py NEW_JOB [BASE_JOB]: over lane-runs/<job> (lane_run.sh fetch first): counts, the commands that did not
exit 0, the per-run verify times (20 slowest), and, without BASE_JOB, the list of files to run on the base
(c4-base-files.txt: not exit 0, a run over 60 s, or one of the 20 slowest); with BASE_JOB the comparison."""
import re
import sys
from pathlib import Path

S = Path(__file__).resolve().parent.parent
RUN = re.compile(r"^\s+([0-9.]+)\s+(\S+) \[([^\]]+)\]$", re.M)


def load(job):
    rows, times = {}, {}
    d = S / "lane-runs" / job
    for line in (d / "table.tsv").read_text().splitlines()[1:]:
        n, label, outcome, secs, peak, summ = line.split("\t")[:6]
        rows[label] = (n, outcome, int(secs), int(peak), summ)
        for t, name, mode in RUN.findall((d / "out" / f"{n}.log").read_text(errors="replace")):
            times[(name, mode)] = float(t)
    return rows, times


new, tn = load(sys.argv[1])
extra = load("eb3-sample")
for k, v in extra[0].items():
    new.setdefault(k, v)
for k, v in extra[1].items():
    tn.setdefault(k, v)
bad = {f: v for f, v in new.items() if v[1] != "exit 0"}
print(f"files {len(new)} of {len((S / 'c4-capped-programs.txt').read_text().split())}; exit 0: {len(new) - len(bad)}; other: {len(bad)}; verify runs timed: {len(tn)}; job seconds {sum(v[2] for v in new.values())}")
for f, v in sorted(bad.items()):
    print(f"  {v[1]}  {v[2]} s {v[3]} MB  {f}  (out/{v[0]}.log)")
slow = sorted(tn, key=lambda k: (-tn[k], k))[:20]
if len(sys.argv) < 3:
    files = sorted(set(bad) | {f for f, _m in slow} | {f for (f, _m), t in tn.items() if t > 60})
    (S / "c4-base-files.txt").write_text("".join(f + "\n" for f in files))
    print("20 slowest:")
    for f, m in slow:
        print(f"  {tn[(f, m)]:8.1f}  {f} [{m}]")
    print(f"to run on the base: {len(files)} files (c4-base-files.txt)")
else:
    base, tb = load(sys.argv[2])
    print("20 slowest (new, base, seconds):")
    for f, m in slow:
        print(f"  {tn[(f, m)]:8.1f} {tb.get((f, m), float('nan')):8.1f}  {f} [{m}]")
    print("over twice and over 60 s:", [(f, m, tn[(f, m)], tb[(f, m)]) for (f, m), t in sorted(tn.items()) if (f, m) in tb and t > 60 and t > 2 * tb[(f, m)]])
    for f, v in sorted(bad.items()):
        b = base.get(f)
        print(f"  {f}: new {v[1]}, base {b[1] if b else 'not run'}")
