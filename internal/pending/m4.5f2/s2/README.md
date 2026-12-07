# M4.5f2 session 2 (2026-12-07): details kept for the record

The session's state log, briefs, agent reports and audit reports are under `build/m4.5f2/s2/` (git-ignored; kept on
the workstation until the owner removes the worktree): `orchestrator-state.md` (every step with its time), `briefs/`,
`<role>-report-<k>.md`, `auditor-report-{D,D-reread,DL,E,F}.md`, `vir-part-d.md` (the VIR contract of Part D, written
before code), `part-{d,e,f}-tests.md` (every new test with its reason), `partD-mismatches-{1,2,3}.md`,
`partD-mutate/partD-mutate-owed.md`, `lint-draft/part-d-rules.md` (the lint's design), `lint-corpus/{PD,PE,PO,DL1,DL2}/` (DL's two rounds of mutants).

## Commits (branch `m4.5f2`)
`690e0012` the vlibc pin back to 1636715 (the owner's answer); `74a9e56b` Commit 4 (Part D, record 0070 items 9 to
13); `2176084e` `selftest_cases52.inc` formatted; `267f2bd5` Commit 5 (Part E); `435061e5` Commit 6 (Part F); `6471ecd7`
Commit 4b, the lint's follow-up after audit DL; the close.

## Audits
- **D** (snapshot `d51f3982`): no blocking; should-fix 1 (cells, structure and array locals and `main`'s globals
  carried by a predicate loop) refused in the reader, the checker and the lowering; 2 (the two-chunk limit) listed; 3
  and 4 (missing self-test cases) added. Re-read (`6a654750`): two reader rules judged too early (a `static` local's
  implicit atoms, an `owning` local after the loop) moved into the settle steps; second re-read (`bbf8affe`) clean.
- **DL** (lint, `82f771e5`): the rules as built held; an ordinary loop's back-edge rows were not required ("blocking"
  by its criterion; three mutants linted clean and verified): built as the lint's follow-up (`lint_loop_row_presence`),
  with a framing-prior widening for a correct emission it had refused and the unit leaves compared in the printer's
  spelling; re-read on `c7ae7f98`: closed, no regression, two admissions left open (A, B: `internal/notes/s9.md`,
  handoff Q-S2-2; the four mutants that verify are in `dl-mutants/` here).
- **E** (`bbf8affe`): no blocking; a vacuity twin moved inside the recursion; `popn.c`'s invariant is VeriFast's own;
  the headers cite audit E's VeriFast runs.
- **F** (`a01fb0fa`, rerun after the Fable reset): no blocking; four wording fixes and three notes taken.

## Runs (the plan's §8)
Baseline (`690e0012`): regen 8,706, self-test 4,227 + 870, rejections 3,114 runs. Joined proofs (`joined`, `joined2`,
`joined3`): every existing file identical, rejection differences only F3 and the new pins. Part D runs 1 to 3 (174
passed + 4 test-side line corrections; 10 + 2; all pass). `viper_mutate.py` over Part D's twins on `joined2`'s Viper:
209 valid mutants of 30 tests, 59 groups, 40 unkilled, 15 of them new, each with a reason (the framing row redundant
with the held row; the `old - i` obligation rows cannot fail in a correct loop; the counter clause had no twin; the
constants of already failing clauses); two twins added after it (not re-run). Part E: 44 passed, then 32. Part F: 70
passed after 6 test-side failures. The full check: green (status entry). Unbudgeted: the il-analyst's 413-file run
(1,347 passed, 21 failed: all new tests before two fixes) and a killed 695-file run (deviation D5).

## For later
- The two-chunk limit (handoff §8, `internal/notes/m8.md`).
- `scripts/check_doc_examples.py` does not compare `[source,console]` blocks with the tool (audit F note 11).
- A getter error cascades to its callers (up to five reports for one cause; audit F note 9): the pages do not yet say
  to fix the getter first.
- `cur_forall_`'s half of the instance-position backstop in `check.cpp` is unreachable (`expr()` refuses first).
- Message wording: "which this function does not hold" for an instance held outside an ordinary loop reads oddly
  (audit E note 6).
