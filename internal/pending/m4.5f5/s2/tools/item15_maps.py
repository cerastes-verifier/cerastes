#!/usr/bin/env python3
"""Record 0073 item 15 over position maps, by rule: every map line whose message field (field 7) is the old call row's text becomes the new text built from the same four names; nothing else changes.

usage: item15_maps.py DIR...      rewrites every `*.map` under the directories in place; prints the number of lines changed per file.
The rule's regexes are those of build/m4.5f5/s2/partl/check_item15.py (edg-backend's), which checks the result.
"""
import os
import re
import sys

OLD = re.compile(r"calls `([^`]+)`, which needs the (list|tree|nodes) `([^`]+)` owns, and folding one node back needs this function to own the whole allocation `([^`]+)` points to, without owning it")


def new_text(m):
    f, noun, x, y = m.groups()
    return f"calls `{f}` without owning the whole allocation `{y}` points to: `{f}` needs the {noun} `{x}` owns, and cerastes folds one node back on demand"


def main():
    total = 0
    for root in sys.argv[1:]:
        for d, _, files in os.walk(root):
            for n in sorted(files):
                if not n.endswith(".map"):
                    continue
                p = os.path.join(d, n)
                raw = open(p, "rb").read().decode("utf-8")
                out, changed = [], 0
                for line in raw.split("\n"):
                    f = line.split("\t")
                    if len(f) >= 7 and (m := OLD.fullmatch(f[6])) is not None:
                        f[6] = new_text(m)
                        changed += 1
                    out.append("\t".join(f))
                if changed:
                    open(p, "wb").write("\n".join(out).encode("utf-8"))
                    print(f"{p}: {changed}")
                    total += changed
    print(f"total {total}")


if __name__ == "__main__":
    main()
