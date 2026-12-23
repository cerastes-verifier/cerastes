#!/usr/bin/env python3
"""The differences compare.py listed, as unified diffs, and grouped by what remains of each after the diagnostics'
numbers are left out.  usage: diffs.py <dir of the phase outputs> <a> <b>
Writes <dir>/lists/<a>-<b>-<kind>.diff; prints, per kind, the entries that differ ONLY in diagnostic numbers (with
the pairs of numbers) and the others."""
import difflib, re, sys
from pathlib import Path
O = Path(sys.argv[1]); A, B = sys.argv[2], sys.argv[3]
NUMBER = re.compile(r"#(\d+)")
for kind, skip in (("vpr", 0), ("rej-out", 1), ("extra", 1), ("list", 0), ("probes", 0)):
    listing = O / "lists" / f"{A}-{B}-{kind}.txt"
    if not listing.exists():
        continue
    names = [line.split(" ", 1)[1] for line in listing.read_text().splitlines() if line.startswith("differ ")]
    chunks, only_numbers, other, pairs = [], [], [], {}
    for n in names:
        a = (O / f"{A}-{kind}" / n).read_text(errors="replace").split("\n")[skip:]
        b = (O / f"{B}-{kind}" / n).read_text(errors="replace").split("\n")[skip:]
        chunks.append("".join(line + "\n" for line in difflib.unified_diff(a, b, f"{A}/{n}", f"{B}/{n}", lineterm="", n=1)))
        if [NUMBER.sub("#N", line) for line in a] == [NUMBER.sub("#N", line) for line in b]:
            only_numbers.append(n)
            for x, y in zip(a, b):
                for p, q in zip(NUMBER.findall(x), NUMBER.findall(y)):
                    if p != q:
                        pairs[(int(p), int(q))] = pairs.get((int(p), int(q)), 0) + 1
        else:
            other.append(n)
    (O / "lists" / f"{A}-{B}-{kind}.diff").write_text("".join(chunks))
    print(f"== {kind}: {len(names)} differ; {len(only_numbers)} only in diagnostic numbers, {len(other)} otherwise")
    if pairs:
        print("   number pairs (old, new, count):", sorted((p, q, c) for (p, q), c in pairs.items()))
    for n in other:
        print("   other:", n)
