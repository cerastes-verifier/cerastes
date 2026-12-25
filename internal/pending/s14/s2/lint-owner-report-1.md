# lint-owner, report 1 (S14 s2): the Viper lint of Part F (K2, record 0077 item 13)

**Outcome: the K2 rules are built beside K1's; no contradiction between the emitted text and the record that needed a stop. The real regeneration lints clean except 4 files, refused by an OLDER lint rule (decision 1 below).**
[R] = run or read this session; [I] = inferred.

## Decision needed
1. [R] `tests/memory/pred_walk_contents.c` and `negative/pred_walk_contents_order.c` (both modes: the 4 problems of `$S/f1/vpr`) put a cell read into a ghost local, `done = concat(done, seq_of(int, n->value))`. `lint_ghost_locals` (record 0074 item 15) refuses that value: "the character `.` stands in no value of a ghost local".
   It is not about walks: a plain function with `seq_of(int, *p)` or `seq_of(int, b->value)` is refused too (probe `lint-owner/probe/ghostread.c`). No test in the tree did this before. `check.sh` lints every test's Viper, so it goes red as the tests stand.
   - (a) test-mutator writes `int v = n->value;` and uses `v` in the ghost line. [R] That variant of `pred_walk_contents.c` emits and lints clean (`lint-owner/probe/contents_local.c`). Line numbers below shift by one.
   - (b) widen record 0074 item 15's lint rule: a change of an older rule, outside Part F.
   - Recommended: (a), and pin (b) as a lint limit (fails closed).

## Files changed (all mine; none committed)
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py` (`KeptUserWalkTests`), `scripts/test_lint_mutate.py` (`KeptClassTests`), `scripts/test_viper_tokens.py`, `scripts/viper_tokens/allowed.txt` (+`lhs`), `scripts/testdata/part_f/` (**NEW, needs `git add`**: 7 programs, `.vpr`, `.map`, README; emitted by this session's build, no Silicon).

## What the lint accepts for K2 (positive identification; everything else with a walk word is refused)
- Wrapper over a user predicate `P_<name>` that is nullable with one nested instance of itself.
- `pgw_<g>`: its six exact lines, over the wrapper of the predicate that `pg_<g>` requires, same type. One applied by no wand is refused.
- Wand: read once from the entry `package` as a template. A side is `acc(PW(x), write)` or `(acc(PW(x), write) && (C))`. `C` holds only ghosts, `true`/`false`, literals, operators, the prelude's operator functions (`c_div` ..., bit functions, `sq_`), `pgw_` of that side's argument, and on the right `old[lhs](pgw_(a))`. Every other occurrence is that text with its arguments and ghosts.
- Ghosts `w_g<k>`/`w_n<k>`: declared with one type, reset (`0`, `false`, `sq_empty()`), assigned at the entry and in the step only. A value holds variables, `t__N`, constants, address functions and operator functions: no memory read.
- Invariants: the wand, then `w_g<k> == <value k>` in order; non-consuming lines (the value's obligations) may stand before each.
- Step: `w_n<k> := value` with rows; `if (v != w_p)` with exactly the link row and the `package` with its 4-line script; where there are ghosts `else { if (<some w_n != w_g>) { package { apply } } }`; then `w_g := w_n`.
- Give-back: `if ((w_r && (perm(W) > none)) && (perm(P(w_c)) >= write))`: liveness row, the `when` row over `pg_` (none without a `when` conjunct), `fold`, `apply`, `unfold`.
- Item 6: own-shape row with `e<k> == w_g<k>`; K2's row `w_r ==> (perm(W) == none)` at every end and enclosing back edge, behind the ordinary rows; backstops per wand shape and wrapper.
- Map (item 12): the categories per line; the script `fold P(w_p)` has exactly the two marked rows. A marked `fold.failed` or two rows of one id anywhere else is refused. The rows of the link and of the passed node share one position, those of the clause another.

## Changes to shared lint code (check these in review)
`parse_map` admits `fold.failed[assertion.false|insufficient.permission]`; the quantified-row rule and the duplicate-id rule exempt only the K2 `fold` lines; a `decreases` on an accepted kept line is no check; the pattern of a landing's inner give-back and of `perm((acc` cover K2. K1's rules are otherwise as before (`KeptWalkTests` all pass).

## `lint_mutate.py`
New classes: `kept-when-dropped`, `kept-when-row`, `kept-fact-weakened`, `kept-old-dropped`, `kept-ghost-assignment`, `kept-ghost-invariant`, `kept-else-untested`, `kept-marks-swapped` (map only: `Mutant.swap_ids`); the older `kept-*` classes read K2's forms (link row, script, give-back, rows, resets, jump steps).

## Proofs [R]
- `$S/f1/vpr` (16,656 files): 4 problems, all decision 1. `$S/f1/st` (5,377): clean but the no-MANIFEST note. `base/vpr` 16,516 and `base/st` 5,367: clean.
- test-mutator's K2 programs emitted with no Silicon (51 files, `lint-owner/probe/out`): clean but the two of decision 1.
- Planning must-fail variants with a shape fault (no give-back, no step, no link row, script without a fold, extra rows) refused on il-analyst-l's targets; the semantic ones pass, as they must.
- Every `kept-*` mutant over `testdata/part_f` refused.
- `test_lint_viper.py` by class: 249 entries, 3060 tests, no FAILED (`Check`, `Row`, `FnCheck` are helper classes, not tests). `test_viper_tokens.py`: 126, OK. `KeptClassTests`: 9, OK.
- `test_lint_mutate.py`, the other 35 classes (rerun after the stash of 15:13:36Z, on the restored tree): 159 tests, no FAILED (`Base` is a helper class: rc 5, no tests).
- The stash: every other run above had finished before 15:13:36Z; only the first run of those 35 classes fell in the window, and it was stopped and discarded.
- Not run: `run_tests.py`, `run_selftests.py`, `test_viper_mutate.py` (not mine), any Silicon.

## Admissions (for `internal/notes/s9.md`; I write nothing under internal/)
- The content of a `when`, a `then` or a ghost's value beyond its words is not read: another clause written the same way in every occurrence passes (the twins and `viper_mutate.py` are the check). With no `when` conjunct no `when` row is asked for.
- A ghost's obligation invariant dropped from the loop is not seen by the walk rules; any non-consuming invariant is read there.
- The source position of the clause's rows is not checked, only that those of one step agree.
- As for K1: where a give-back stands.

## For others
- test-mutator: `viper_mutate.py`'s walk classes must know K2 (and two map rows on one line); see decision 1.
- After the final binary: `bash $S/lint-owner/fx.sh <cerastes>` refreshes `testdata/part_f` (no Silicon); then rerun `KeptUserWalkTests` and `KeptClassTests`.
- Briefing 2 (question 1421) is **not started**: I am past 300k tokens; a fresh agent takes it from `$S/lint-owner-state.md`. `part-e-rows.md` did not exist at 15:12Z.

## Counsel calls
None.
