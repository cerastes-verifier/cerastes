#!/usr/bin/env python3
"""The close: plan.md's row, the Done table, s13.md's pointer, the index.  argv: the tree, the sentence on the full check, the commits."""
import pathlib, sys
W = pathlib.Path(sys.argv[1]); CHECK = sys.argv[2]; COMMITS = sys.argv[3]
def sub(rel, pairs):
    p = W/rel; s = p.read_text()
    for o, n in pairs:
        assert s.count(o) == 1, (rel, o[:80], s.count(o)); s = s.replace(o, n)
    p.write_text(s)
s = (W/"plan.md").read_text()
row = next(l for l in s.split("\n") if l.startswith("| 6 | **S13 Deeper automatic folds**"))
scope = next(l for l in s.split("\n") if l.startswith("| **S13 Deeper automatic folds** |"))
sub("plan.md", [(row, f"| 6 | **S13 Deeper automatic folds** | done sessions only | **done but for its full check** (2026-12-24; {CHECK}): 1 session of the planned 1; one Fable read of its diff is owed before row 9 (`m4.8.md`) |"), (scope + "\n", "")])
sub("internal/notes/README.md", [("| `s13.md` | S13 Deeper automatic folds: a pointer to its plan (planned 2026-12-24) |", "| `s13.md` | S13 Deeper automatic folds: done (2026-12-24) but for the joint full check; a pointer to its plan and record |")])
(W/"internal/notes/s13.md").write_text(f"""# S13 Deeper automatic folds: done but for its full check

Built on 2026-12-24 in one session; {CHECK}: `.claude/plans/s13-deeper-folds.md`, record 0073 "Amended by S13" (items 17 and 18, "As built (S13)"), questions 1200 to 1213. Commits: {COMMITS}. What it leaves: `internal/notes/m8.md` and `m4.8.md`, "From S13 session 1". Reports and tools: `internal/pending/s13/s1/`.
""")
p = W/"internal/notes/done.md"
p.write_text(p.read_text().rstrip("\n") + f"""
| **S13 Deeper automatic folds** (record 0073, "Amended by S13"; plan `.claude/plans/s13-deeper-folds.md`) | **built (2026-12-24, the one session planned)**: the owner's row of 2026-12-08 (answers 1200 to 1203). Where a list or tree owned through fields is handed over, cerastes closes every node the function opened, the deepest first, as deep as the function can have nodes open; a statement that reads, writes or frees through links opens each node on the way, and a `switch`'s condition opens nodes as an `if`'s does. Folds of a user's predicates stay written (M8). Ten approved flips; {CHECK} |
""")
