# lint-owner-c, report 1 (S14 s1): R1's two items for Commit 1, in $W/scripts

**Outcome: both built and proved; Commit 1 can take the worktree. One open choice (below): a third false refusal of Commit 1's lint that I found, patch ready, NOT applied.** [R] = run or read this session.

## Built
1. A `return` directly in the loop behind an inner walk: its step is accepted in its landing only behind the inner give-backs: **at least one before it and none after it** (`_kept_jumps.behind_inner_back`). The second half is mine, stricter than R1's prototype (which took `[gb M2, step, gb M1]`); it is item 5's order. [R] a program with two inner walks emits `[gb M2, gb M1, step, gb L]` and lints clean.
2. Resets: `any(place < lp.head < at[0] ...)`, as the prototype; the message says "before any loop inside it".
- Class `kept-reset-moved` (`lint_mutate.py`): each ghost reset moved to right before its walk's give-back. Fixtures `return_behind_inner` (R1's d1) and `walks_in_if` (R1's w5), from `wbin`, no Silicon; `part_k/` is now 3.6 MB; README updated. Three tests in `KeptWalkTests`, one in `KeptClassTests` (class count 14 -> 15).
- [R] The new tests fail on the lint as it was (5 failures: the fixture refused, and each of the five reset subtests).

## Proofs [R]
- `KeptWalkTests` 37 OK; `KeptClassTests` 6 OK; `test_lint_mutate.VerdictTests` 12 OK; `test_lint_viper.py` by class: 244 TestCase classes OK, 3015 tests (my list also ran the helpers `Check`, `Row`, `FnCheck` as tests: 3 "failures" that are no test classes).
- Refused: Audit KL's 20 mutants (76 problems, as before) and R1's 10 `R_*`.
- Clean: `newk3` 204, `audit-r1/regen` 204, `audit-r1/{d,cout,e}` 26, the T-K programs of `k2/vpr` 6.
- Not run: `test_lint_mutate.py` whole, the whole regeneration with this lint in $W (the Part C copy, which lacks these two items, linted c2's 16292 + 5301 files clean), any Silicon.

## Your choice: a third false refusal in Commit 1's lint
[R] `while (p != NULL && !done(k))` over a kept walk in C++20 (`lint-owner-c/r1/cond/cond.c`, `wbin`) prints its test `if (!t__0) {`; the lint knows only `if (!(..))` and refuses: "a jump that leaves the loop of the walk 0 has the step ...". The same for any condition that is a temporary (a call, `||`/`&&` over one, a loaded `bool`). Fails closed; it turns `check.sh` red only at the first such test. Patch with its test: `lint-owner-c/r1/testform.patch` (`git apply --check` passes; on a copy `KeptWalkTests` 38 OK and the program clean). Say "apply" or leave it: Part C's patch holds the same repair anyway.

## For Part C (so far, in my copy, not in $W)
- [R] Today's lint already admits a head `unfold`. No rule can refuse one in an ORDINARY loop: `for (;;) { if (!(n->next != NULL)) break; ..free(n).. }` (no walk) is written exactly as a `while` with that condition would be (inserted `unfold`, rows, lone `if (!(..)) { goto l_brk }`). The briefing's "in any other loop it stays refused as today" then means the older rule only (the loop holds or declares the variable). Built: in a kept walk, before the test, `unfold`s only over the cursor or a chain from it, and a member of such a node read only behind its `unfold`.

## Counsel calls
None.
