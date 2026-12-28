#!/usr/bin/env python3
"""Planning spike for M4.5e1f (question 242, order D): in the emitted Viper of a call, move the marked rows of an OWNED range
atom (a quantified `acc` with no amount over the atom's bound base) to stand before the atom's shape row.  Unguarded atoms
only (a marked row inside `if (g) { }` is left and counted).  Writes <out> and <out>.origin."""
import re, sys
SHAPE = re.compile(r"^\s*assert \(\(\((t__\d+) != null\) && .*&& \(\(?offset_of\(\1\)(?: \+ [^()]*| \+ \(.*\))?\)? \+ (t__\d+|\d+)\) <= len\(block_of\(\1\)\)\)?$")
SHAPE2 = re.compile(r"^\s*assert \(+(t__\d+) != null\) && .*len\(block_of\(\1\)\)\)*$")
CALL = re.compile(r"^\s*(?:[\w, ]+ := )?(?:f_|fnptr_call_)\w+\(")
def owned_marked(line, b):
    return (line.lstrip().startswith("assert forall") and f"block_of({b})" in line and " ==> acc(" in line
            and re.search(r"\.[vd]_\w+\)$", line) is not None)
def main(src, dst):
    lines = open(src).read().split("\n")
    idx = list(range(1, len(lines) + 1))
    moved = skipped = 0
    i = 0
    while i < len(lines):
        m = SHAPE.match(lines[i]) or SHAPE2.match(lines[i])
        if m:
            b = m.group(1)
            j = i + 1
            take = []
            while j < len(lines) and not CALL.match(lines[j]) and not lines[j].startswith("}") and "label " not in lines[j]:
                if owned_marked(lines[j], b):
                    take.append(j)
                j += 1
            if take:
                rows = [(lines[t], idx[t]) for t in take]
                for t in reversed(take):
                    del lines[t]; del idx[t]
                for k, (text, o) in enumerate(rows):
                    lines.insert(i + k, text); idx.insert(i + k, o)
                moved += len(rows)
                i += len(rows)
        i += 1
    open(dst, "w").write("\n".join(lines))
    open(dst + ".origin", "w").write("\n".join(str(x) for x in idx))
    print(f"{dst}: {moved} marked row(s) moved")
main(sys.argv[1], sys.argv[2])
