#!/usr/bin/env python3
"""Flips P map update (record 0065 item 3).  usage: fp1_maps.py <fp1 regen dir> <testdata dir>... [--apply]
Index every `permission` line of the fp1 maps by (file, line, col, old message = message with the clause removed) -> set of new messages.
For each testdata map line whose message is the OLD form of a permission row: matched (file present in the index) -> the index's unique new
message; unmatched -> reported (and the place rule's prediction shown).  With --apply only lines whose new text is unique are rewritten
(message field only)."""
import re, sys, collections
from pathlib import Path
CL = re.compile(r"(, or (?:`[^`]*`|the pointer) may be one past the end of its object)$")
args = [a for a in sys.argv[1:] if not a.startswith("--")]
apply = "--apply" in sys.argv
index = collections.defaultdict(set)
n = 0
for m in Path(args[0]).rglob("*.vpr.map"):
    for ln in m.read_text().split("\n"):
        f = ln.split("\t")
        if len(f) < 7 or f[2] != "permission":
            continue
        old = CL.sub("", f[6])
        index[(f[3], f[4], f[5], old)].add(f[6])
        n += 1
print("fp1 permission entries", n, "keys", len(index))
OLD_RE = re.compile(r"^(reads|writes) .* without owning it: the object it points to may have ended$")
stats = collections.Counter()
for d in args[1:]:
    for m in sorted(Path(d).rglob("*.vpr.map")):
        lines = m.read_text().split("\n")
        changed = False
        for i, ln in enumerate(lines):
            f = ln.split("\t")
            if len(f) < 7 or f[2] != "permission" or not OLD_RE.match(f[6]):
                continue
            key = (f[3], f[4], f[5], f[6])
            got = index.get(key)
            if got is None:
                stats["unmatched"] += 1
                print("UNMATCHED", m.name, f[3], f[4], f[5], f[6][:90])
                continue
            if len(got) != 1:
                stats["ambiguous"] += 1
                print("AMBIGUOUS", m.name, key[:3], sorted(got))
                continue
            new = next(iter(got))
            if new == f[6]:
                stats["same"] += 1
            else:
                stats["changed"] += 1
                print("CHANGE", m.name, f[3], f[4], f[5], "|", f[6][:60], "->", new[len(f[6]) - 40:])
                if apply:
                    f[6] = new
                    lines[i] = "\t".join(f)
                    changed = True
        if apply and changed:
            m.write_text("\n".join(lines))
print(dict(stats))
