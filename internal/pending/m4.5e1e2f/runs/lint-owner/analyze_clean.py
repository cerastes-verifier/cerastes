#!/usr/bin/env python3
"""analyze_clean.py <bat.tsv> (lane lint root): independent check of the CLEAN witness mutants (never reads the lint).
For each clean mutant of witness-entry-dropped / witness-comment-dropped / witness-type-bogus / witness-entry-renamed: the rows of the root(s) in the method's text; does any row of the root's group STATE A COUNT
(a bound `(j < N)` or `len(...) == N` with N > 1: the shape a table would explain)?  A clean mutant whose root's group states a count > 1 is a SUSPECT (a table-reading group without an entry that the lint accepted)."""
import re, sys, collections
from pathlib import Path
sys.path.insert(0, "scripts")
import lint_mutate as lm
def root_rows(lines, meth_line, root):
    # method extent
    end = next((i for i in range(meth_line, len(lines)) if lines[i].startswith("method ")), len(lines))
    rows = []
    for i in range(meth_line, end):
        l = lines[i]
        if root in l and not l.startswith("method "):
            rows.append(l)
    return rows
tot = collections.Counter(); sus = []
for row in Path(sys.argv[1]).read_text().splitlines():
    f = row.split("\t")
    if f[0] != "CLEAN" or not f[1].startswith("witness-") or f[1] in ("witness-added-formal",):
        continue
    cls, path, line, desc = f[1], f[2], int(f[3]), f[4]
    lines = Path(path).read_text().split("\n")
    head = lines[line - 1]
    w = lm.witness_of(head)
    if cls == "witness-comment-dropped":
        roots = [e.partition("=")[0] for e in w[1]] if w else []
    else:
        m = re.search(r"`([^`]+)`", desc); roots = [m.group(1)] if m else []
    states = False
    for r in roots:
        for l in root_rows(lines, line, r):
            # a count a TYPE's table could explain: a member's length `len(member(..)) == N` (N > 1) or an INNER bound `(j < N)` / `(l < N)` (the outer bound `(k < N)` is the global's or the range's
            # own length, which no type table states)
            if any(int(m.group(2)) > 1 for m in re.finditer(r"(len\(member\(.*?\)\) == )(\d+)", l)) or any(int(m.group(2)) > 1 for m in re.finditer(r"(\([jl] < )(\d+)", l)):
                states = True
    tot[(cls, "states a count" if states else "no count stated")] += 1
    if states and len(sus) < 400:
        sus.append((cls, path, line, desc))
for k, v in sorted(tot.items()): print(k, v)
for s in sus[:25]: print("SUSPECT", s)
print("suspects", len(sus))
