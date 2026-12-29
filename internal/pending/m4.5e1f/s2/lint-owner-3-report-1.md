# lint-owner-3: audit PL's S1, note 1, note 2 (2026-12-29T06:08Z)

## Change (scripts/lint_viper.py, the loop form only)
- S1: `_least_entry` now walks from a place's first `kb__` or statement line (heap part: its statement) to the `while`.  Line kinds as before
  (assert, `x :=`, `if` head, `}`, accepted inhale, `var`, label); the only label is `label lh_<loop>`; no method call; no assignment of a name in the
  place's reads (statements, `kb__` values, guard, amount).  A `kb__` assignment is exempt (its one assignment is checked by `_least_place`).
  Each place checks its own window; the first place's window is the loop's window, so a call or label anywhere in it is refused.
  Not the fully positive form for assignments: the lowering may also put other snapshots there (`kl_`, `hp_`, written atoms' amounts), so a list of
  allowed targets would be longer and could refuse real text.
- Note 1: an unparenthesized mix in the guard of the `none` row is a refusal, not a ValueError.
- Note 2: the `var` line of `kr_` and `kb__` is at the method's top level, above the statements (refused in the body or behind the loop).
- LeastPlace has two new fields (`first`, `reads`); the block comment says the two new conditions.

## Tests (scripts/test_lint_viper.py, LoopLeastTests)
Five new test methods (call, assignment, label, guard mix, declarations).  Against the lint as it was before this change: 23 failures and 1 error
(the ValueError); 5 of the failures are the fixtures test, an artefact of the oracle copy lacking internal/ (S/lint-owner-3/oracle.log).
lint_mutate.py and test_lint_mutate.py unchanged: a label mutant in kr-between was tried and taken back (LoopLeastClassTests pins 8 per class).

## What ran (final sources unless said)
| Check | Result |
|---|---|
| LoopLeastTests + LeastStatementTests | 64 OK |
| LoopLeastClassTests + LeastClassTests | 5 OK |
| loop files: orch/st-p3, test-mutator-3/out-p3a/vpr, testdata/least (211; 175 bindings) | 4 refused: range_loop_least_element* (the known element-conjunct gap, as before) |
| loop files of orch/st-p4 (111 distinct) | 0 refused |
| loop files of p4reg, il-analyst-4, testdata/least (330 distinct) | 0 refused; 4 smoke-el files have no map, not linted |
| the lines between statements and `while` in st-p3/st-p4/p4reg | only the known kinds; assignments are kb__/kr_/kav_/kad_ only |
| auditor's plants (S/auditor-pl/plants, lint_least only) | every S1 plant refused (base reassigned, calls, labels), and the three `var` plants |
The accepted plants are those of the auditor's notes 3, 4 and the owner's limits (not in scope).  The three whole suites: not run by me (see below).
The plants run and the corpus runs came before a last comment-only edit of lint_viper.py.

## One slip
My first test call was `python3 -m unittest` on the whole scripts/test_lint_viper.py (a whole suite, yours to start).  I killed it (my own two pids)
after about 3 minutes; no result was taken from it.

## Final checksums (md5)
0077a0642172ff30a0edc504097eb073  scripts/lint_viper.py
791bc5fc9af5c96de20742ee6a28557c  scripts/lint_mutate.py
69d41ecbb8efa4ab52f880a20e128a65  scripts/test_lint_viper.py
010ec4b4ec6097c15f054c650f28d5df  scripts/test_lint_mutate.py
