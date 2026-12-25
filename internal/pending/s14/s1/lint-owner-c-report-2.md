# lint-owner-c, report 2 (S14 s1): Part C's lint, in $W/scripts

**Outcome: built and proved; Commit 2 can take the worktree's lint files.** No open decision. [R] = run or read this session.

## Files (mine, in $W; `scripts/check.sh` in the status is not mine)
`scripts/lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `testdata/part_k/README.md`; NEW `testdata/part_k/cond_chain.{c,vpr,vpr.map}` (86 KB of Viper, frozen c2, no Silicon; `part_k/` 3.7 MB).

## What is accepted (in a kept walk's loop, before its test)
- The test: the first `goto` to the loop's `l_brk`, alone in an `if (!(..)) {` or `if (!t__N) {` directly in the body (`testform.patch`'s repair, with its test).
- Every `unfold` there is the guarded block over the cursor or a chain that starts at it; a bare `unfold` or one over another variable is refused.
- A member of such a node is read there only behind that node's `unfold` (a pointer held in a temporary `t__N` is followed; a payload's cells need their node's).
- Ordinary loops: no new rule, as you ruled; the docstring says why. The older rule stays (the loop holds or declares the variable).
- Class `kept-head-unfold` (15 -> 16): over another variable (`w_p`), moved behind the test, copied into an ordinary loop that does not hold the cursor.

## Proofs [R], all with the final lint of $W
- `test_lint_viper.py` by class: 244 classes, 0 failed, 3020 tests. `KeptClassTests` + `VerdictTests`: 19 OK.
- c2's regeneration: `$S/c2/vpr` 16292 files clean, `$S/c2/st` 5301 files clean; the C drafts' Viper 26 files clean (of 15 `.c` drafts found, not 16; the two `reject` drafts emit none).
- Not run: `test_lint_mutate.py` whole, `run_selftests.py`, `run_tests.py`, any Silicon.

## Admissions
- An `unfold` before an ordinary loop's test (above).
- A walk's condition that reads a node's member through anything but the path or a `t__N` assigned from it is not followed (none seen); Silicon's permission row would report a missing `unfold` there (fail-closed).

## Counsel calls
None.
