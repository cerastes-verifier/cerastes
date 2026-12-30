#!/usr/bin/env python3
"""paircheck.py TREE LIST: over the restored files, (1) every complete-object test stands with C's order of the same two operands: on the same line right before it
(a statement), or as an `assert` row with the value in the same method (code); (2) the context of each statement of C's order on a requires/ensures/invariant line."""
import re, sys, collections
sys.path.insert(0, "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/tools")
import unorder
tree, listing = sys.argv[1], sys.argv[2]
bad = 0; nrow = 0; nstmt = 0; ctx = collections.Counter(); examples = {}
for rel in open(listing).read().split():
    text = open(f"{tree}/{rel}").read()
    method = ""; rows = collections.defaultdict(set); values = collections.defaultdict(set)
    for ln, line in enumerate(text.split("\n"), 1):
        m = re.match(r"^(method|function|predicate) (\S+?)\(", line)
        if m:
            method = m.group(2)
        start = 0
        while True:
            k = line.find("(lvloc(block_of(", start)
            if k < 0: break
            start = k + 1
            a = unorder.operand(line, k + len("(lvloc(block_of("))
            mid = f"(lvloc(block_of({a})) == lvloc(block_of("
            if not line.startswith(mid, k): continue
            b = unorder.operand(line, k + len(mid))
            test = f"(({a} != null) && ({b} != null)) && (lvloc(block_of({a})) == lvloc(block_of({b})))"
            if test not in line:
                print("ODD lvloc equality", rel, ln); bad += 1; continue
            found = None
            for op in ("<=", "<", ">=", ">"):
                st = f"({test}) && ({unorder.c_order(a, b, op)})"
                if st in line:
                    found = st; break
            if found:
                nstmt += 1
                head = line.strip().split(" ", 1)[0]
                i = line.find(found)
                before = line[max(0, i - 3):i]; after = line[i + len(found): i + len(found) + 6]
                key = (head, "neg" if before.endswith("!(") else "pos", after.strip()[:4])
                ctx[key] += 1; examples.setdefault(key, f"{rel}:{ln}")
            else:
                # the row of a code ordering: the whole of an assert (maybe under a guard), and the value in the same method
                nrow += 1
                rows[method].add((a, b, ln))
        for m2 in re.finditer(r"\(rank\(", line):
            a = unorder.operand(line, m2.end())
            values[method].add(a)
    for meth, rs in rows.items():
        for a, b, ln in rs:
            if a not in values[meth]:
                print("ROW WITHOUT VALUE in method", rel, ln, meth); bad += 1
print(f"statements of C's order: {nstmt}; code rows: {nrow}; problems: {bad}")
for k, n in sorted(ctx.items()):
    print(n, k, examples[k])
