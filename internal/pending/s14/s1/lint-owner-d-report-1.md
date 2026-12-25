# lint-owner-d, report 1 (S14 s1): audit R2's items, in $W/scripts (before Commit 2)

**Outcome: all three items built and proved; the lint files can go into Commit 2.** Two departures from the briefing's words to confirm (below). [R] = run or read this session, [I] = inferred.

## Built (`scripts/lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `testdata/part_k/`)
1. **Items 1 and 2 of R2** (`_kept_test`; R2's prototype, read and built): the loop's test is also `if (!loc(member(..), i).v_bool) {`; a test shape behind an assignment of the cursor in the body is a user's `break`.
   - I added one arm R2 did not have: `if (!loc(GB_<name>(), 0).v_bool) {` (a global). [R] the only programs I could emit with it fail (`permission`), so it is item 3's reason (no error of the lint's own), not a verified program.
2. **Item 3** (`_kept_head_unfolds`): the order is demanded only where an `unfold` of that node stands before the test. [R] `geti(&c->value)` in a condition lints clean.
3. **Older gap** (`lint_jumps`): every `label l_brk__N` needs a `goto l_brk__N` before it in its method. [R] R2's three `nt_q_*` mutants refused.
- Mutation classes: `loop-test-dropped` (general, outside every slice) and `kept-jump-step-dropped` (the whole step at a jump). `kept-head-unfold`'s "behind the test" is now "behind the rows that read its node". KEPT_CLASSES 16 -> 17.
- Fixtures (NEW, encoder output of frozen cb2, no Silicon; **`git add` them**): `part_k/cond_flag.{c,vpr,vpr.map}`, `cond_addr.{c,vpr,vpr.map}`, `for_break.{cpp,vpr,vpr.map}`; `part_k/` 4.1 MB; README updated.

## Departures to confirm
- **"inside its loop" is checked as "before it in its method".** [I] A loop's label is not tied to its loop by position (split blocks can stand between; a `switch` label can follow a loop), and unique jump ids put a loop's `goto` inside it anyway. R2 worded it "in its method".
- **Lint self-tests of Commit 1/2 that asserted a refusal now assert less** (no `expect:` line is touched): in `KeptWalkTests`, a head `unfold` dropped or moved behind the test is no longer a problem where no other `unfold` of the node stands before the test.
  [R] in `cond_chain` the older chain rules still refuse the root's block moved or dropped; in `cond_flag` the dropped block is admitted (asserted). It fails closed: fewer permissions, Silicon's `permission` row [I, R2's and Audit C's runs].

## Proofs [R]
- `test_lint_viper.py` by class: 244 classes, 0 failed, 3027 tests. `test_lint_mutate.py` whole by class (`tools/lintmut.sh`): 35 logs, 160 tests, none FAILED (`Base rc=5` = no tests in the helper class).
- Lint clean: `c2/vpr` 16292, `c2/st` 5301, `base/st` 5282, `newk3` 204, the C drafts 26; every `testdata` file with a `goto l_brk` (checked before the global arm and the docstring edits; the class tests read them after).
- Refused: R1's `R_*` 10 of 10 (13 problems); KL's `mut-conv` 20 of 20 (76 problems, CLI; 4 are refused by the line gate only, so `lint_vpr()` alone accepts them, as before my change); R2's `mut/` 9 of 11.
  The two accepted (`t_for.cpp.all214`, `o_old.cpp.all213`) drop the step of a `break` before any assignment of the cursor: the step does nothing there.
- Over `testdata/part_k`: every mutant of the kept classes refused (`kept-jump-step-dropped` 4 at that run); `loop-test-dropped` 66 over all of `testdata`, 0 accepted.
- Not run: `run_selftests.py`, `run_tests.py`, `viper_mutate.py` (not mine; it and its test show as modified by another). Silicon: 6 probe runs through `memrun`, none of a mutant.

## Sentences for `internal/notes/s9.md` (yours to file; replace the bullet at line 419)
- **A walk's `break` whose block is `if (!X) { break; }` with no assignment of the cursor before it** (the first jump of a `for (;;)` walk, say) is read as the loop's test, so a dropped step there is not seen. It is harmless: the cursor is still `w_p` and the step does nothing (audit R2). Behind an assignment of the cursor the same shape owes its step.
- **A constant test** (`if (!(false))`, `if (!t__N)` over a temporary set to `true`) is admitted: the lint reads a test's form, not its content.
- **The break-label rule** (every `label l_brk__N` has a `goto l_brk__N` before it in its method, every loop) sees a dropped test only where the loop has no other jump to the label.
- **The order of a walk's condition** (`unfold` before the read) is demanded only where an `unfold` of that node stands before the test: a dropped one, or one moved behind the test, may pass the lint (Silicon's `permission` row sees it). A condition with `geti(&c->value)` is given no `unfold` and fails as `null-dereference` and `permission`.

Record 0077 item 13 names neither the break-label rule (it is for every loop: record 0067 / 0014 item 9) nor the head order; if you want either in rule text, that is yours.
## Counsel calls
None.
