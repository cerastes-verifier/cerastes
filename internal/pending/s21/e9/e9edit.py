#!/usr/bin/env python3
# e9edit.py <in.vpr> <out.vpr> [--all]: the flag row(s) of a loop invariant's application become ending rows at the entry and the back edge
# (hand model of the planned apply_inv change).  --all takes every `uninitialized` loop row, the quantifier's too.
import re
import sys

src, dst = sys.argv[1], sys.argv[2]
every = "--all" in sys.argv
lines = open(src).read().split("\n")
rows = []
for entry in open(src + ".map").read().split("\n"):
    f = entry.split("\t")
    if len(f) > 6 and f[1] == "invariant.not.established" and f[2] == "uninitialized":
        if every or "this loop invariant calls" in entry:
            rows.append(int(f[0].split(":")[0]))
rows = sorted(set(rows))
conds = [lines[n - 1].strip()[len("invariant "):] for n in rows]
assert rows, "no application flag row"
whiles = [k for k, t in enumerate(lines) if t.strip().startswith("while (") and k < rows[0]]
w = whiles[-1]
# the label before the `while`, and the body's closing brace
lab = w - 1
assert lines[lab].strip().startswith("label "), lines[lab]
ind = lines[w][: len(lines[w]) - len(lines[w].lstrip())]
open_ = next(k for k in range(w, len(lines)) if lines[k] == ind + "{")
close = next(k for k in range(open_, len(lines)) if lines[k] == ind + "}")


def ending(pad):
    out = []
    for c in conds:
        out += [f"{pad}if (!({c})) {{", f"{pad}  assert false", f"{pad}}}"]
    return out


new = lines[:lab] + ending(ind) + lines[lab:close] + ending(ind + "  ") + lines[close:]
open(dst, "w").write("\n".join(new))
print(f"{len(rows)} row(s) at vpr lines {rows}")
