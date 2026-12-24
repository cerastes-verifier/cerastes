#!/usr/bin/env python3
"""Commit 3 (Part D): the record's As built, the notes, one page sentence.  argv: the tree, Commit 2's hash, the sentence on Part V's lane."""
import pathlib, sys
W = pathlib.Path(sys.argv[1]); C2 = sys.argv[2]; LANEV = sys.argv[3]
S = pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1")
def sub(rel, pairs):
    p = W/rel; s = p.read_text()
    for o, n in pairs:
        assert s.count(o) == 1, (rel, o[:80], s.count(o)); s = s.replace(o, n)
    p.write_text(s)
def app(rel, text):
    p = W/rel; p.write_text(p.read_text().rstrip("\n") + "\n" + text)
a = (S/"rec/asbuilt.md").read_text().replace("@@C2@@", C2).replace("@@LANEV@@", LANEV)
assert "@@" not in a
app("internal/decisions/0073-owning-trees-and-mutual-cycles.md", a)
sub("doc/modules/ROOT/pages/memory.adoc", [("* a dereference that cerastes does not open the node for: in a loop, through the first link\n  of a structure (`+s->head->value+`; read the value before the loop), and in the condition of a\n",
    "* a dereference that cerastes does not open the node for: in a loop, through the first link\n  of a structure (`+s->head->value+`; read the value before the loop), and the same in a lemma\n  (which holds what it reads by `cerastes_reads`); in the condition of a\n")])
app("internal/notes/s14.md", "\n" + (S/"rec/s14-line.txt").read_text())
app("internal/notes/m8.md", """- **Slow** (fails closed): a node with three payloads beside two plain block sites gave no result in 280 s under load (`internal/pending/s13/s1/audit-r1/`, `x01`, `x02`, the correct `c01`; the base timed out on `x01` too); one function over a tree and a list with many chains, none in 300 s (`audit-r2/p/a1_adjacent.c`).
- **Texts that could say more** (true or older; `test-mutator-b-report-2.md`, `-3.md`): on a cycle the last held row still advises `CERASTES_FOLD`; two links to one node at different levels are reported as a missing allocation or list, not as sharing; "may share a block with a block site" where it is that block; paths print as `(n->next)->value` in rows of a read.
""")
app("internal/notes/m4.8.md", """
## From S13 session 1 (2026-12-24)

- **Owed before M4.8: one Fable read of S13's whole diff** (the owner, question 1202): `git diff 76b9c7b7..<S13's last code commit>` on `s13` or its merge; the commits are named in `internal/handoff.md` until it is done. Where to look first: `fold_node` and `inserted_unfold` in `src/vir/lower.cpp`, `link_chain` in `vir.cpp`, `read_fold_block` and `chain_unfold_problem` in `scripts/lint_viper.py`.
- **The lint, older false alarms, no corpus program** (fail closed): a heap value passed to a lemma, `CERASTES_GHOST(one(s->head->value))` (re-read 2, R2-2); a by-value structure member in a plain block site beside a list (Audit FL, FL-3); a vlibc site beside a list and `NULL` as the site argument (re-read 1).
- **The lint, admitted and left** (Audit FL, FL-4; re-read 2, R2-3): `&& false` and a wrong type on both halves of a cell inside a plain block site beside a list (no worse than a site alone); a chain's root of another variable of the method, and another member index at a holder's first step (Viper checks the `unfold`).
- **The lint: rule L3 judges no value of a lemma's `t__<k>`** (lint-owner-b's report 2): a second statement on such a line is refused by the token-level check alone (record 0067 item 17).
- **The mutation lane over item 17 was narrowed by row** (1,250 mutants would not fit an hour): the failing nested rows of all 22 tests that have one, every nested row of seven tests; the passing rows of the others were not mutated (`internal/pending/s13/s1/test-mutator-c-report-1.md`).
""")
app("internal/notes/process.md", """
## From S13 session 1 (2026-12-24)

- **A backstop that hides behind an error disappears when the error is lifted:** the record of the first node beside its own block site ended in exit 3 before S13, but only with one node open; with two, the `permission` of the second node stood in front. Ask of each lifted error: which older failure did it cover (Audit F, B1; question 1208)?
- **A statement that is inserted needs a list of every place where such a statement is refused** (a loop, a lemma): the planning looked at loops, the lemma came up while the developer notes were written (question 1212).
- **Two readings of a "must-fail that should verify":** the plan's "through a cast" was a limit that did not exist; an auditor's run of the draft pin showed it (question 1211). Run the pins of "Not built" as soon as there is a build.
- **A green test run says nothing about the lint:** the lemma pair passed its 30 runs and would have turned `check.sh`'s Viper lint red (re-read 2, R2-1). Lint the regeneration of the final cut before the commit, with `build/env.sh` sourced and the self-test's files named one by one (`lintf.sh`, `lintst.sh`).
- **Look at the parts of a script's result, not at its last status:** `lintf.sh` ended with 0 while one of its two lints had not.
- **An inverse transform pays off twice** (`tools/unnest.py`): it proves the corpus and it found a missing note on a new row; test it with dropped rows, and close the cases it only notes.
""")
