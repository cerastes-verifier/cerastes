# il-analyst-L (third instance), report 1: Part C in the lowering (`Stmt::at_head`)

**Outcome: built and measured; no open decision. Patch `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/il-analyst-l-c/partc-lower.patch`** (against k1 207386f912; `patch -p1` dry run on $W passes). $W/src untouched (equal to k1) [R: `diff -rq k1-wt/src W/src`, empty].
It touches `src/vir/lower.cpp`, `src/viper/selftest.cpp` (one call), `src/viper/selftest_cases101.inc` (5 cases), `scripts/check.sh` (VIR_CASES_MIN 5295 -> 5300). Lower-side only: edg-backend-b's `partc.patch` is the other half of Commit 2.
Side tree `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/il-analyst-l-c-wt` = k1 + `partc.patch` + mine.

## Item 1: what was built [R: lower.cpp of the side tree]
- In `loop()`: a kept walk's leading `at_head` statements of the body are lowered (`lower_head_unfold` -> `inserted_unfold`, the ordinary guarded `unfold`) after `w_p := v`, the resets and the case splits, and before the condition's rows and its test.
- In `stmt()`: an `at_head` statement that no loop lowered is an internal error; otherwise skipped (not lowered twice). A head unfold on a loop whose condition reads nothing: internal error. Both fail closed.
- The `for` step's `unfold`s need nothing: `stmt(*s.step)` lowers them after `label l_cont` and before `v = v->next`.

## Is the condition read anywhere else? [R: the uses of `s.expr` in `loop()`, and the emitted text]
No. It is lowered once: in the body (the `top_test` branch: a condition that touches memory). The other branch (invariant obligations) is for conditions that touch nothing, `do` for `do ... while` (no kept walk). The other uses are syntactic scans (assigned names, effects).
Nothing evaluates it at the entry, for the measure (the user's clause and the predicate) or after the loop (the exit is `goto l_brk` on the test). So there is no read with the node closed.
## Item 2: leaving by the test
No step (`v == w_p`); `w_c := v` after the label, and `G`'s fold on demand closes the open node: seen in `run/own_walk_cond_next.c23.vpr` (an `unfold` for the write `c->next = m` after the loop, then `G`) [R].

## Item 3: self-test [R]
`s14c_walk_cond_next` (head unfold before the test; give-back with the node open), `_cond_chain`, `_for_step` (with `continue`), `_for_append` (condition and step), `_cond_null_cursor` (must-fail: `null-dereference`).
`cerastes-vir-selftest`: 5300 lowering + 1642 rejection cases, 0 problems; the 5 new and the 13 `s14k_*` files through Silicon (`run_tests.py -j 2`): 18 passed, 0 failed.

## Item 4: end to end [R: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/il-analyst-l-c/run/summary.txt` and `*.log`]
The test-mutator's 10 Part C drafts, c23 and c++20, once: 20 of 20 as expected (5 positives verified; 5 twins one `null-dereference` error at the expected line), 5 to 10 s each.
The `native-ok` lines of the positives were NOT run (that is the runner's contracts pass).

## Byte identity [R]
Regeneration (no Silicon) of the same test set from k1's tree and build and from the side tree: 16088 of 16088 written each; `tools/cmpvpr.py`: 32178 files compared, only `MANIFEST` (run-id line) and `.regen.lock` (pid) differ.
So every `.vpr` and `.map` is byte for byte k1's. (The corpus holds no kept walk with a dereference in its condition or step yet: the test-mutator's drafts are not in `tests/`.)
A first attempt was stopped and discarded: `regen_vpr.py` takes `cerastes-fe` from the tree's `build/env.sh`, not from the caller's `CERASTES_FE`, so both sides must run from their own trees.

## Two extra probes (`il-analyst-l-c/probe/`, c23) [R]
- `return` inside a walk with `while (c->next != NULL)`: verified.
- The same walk with `break`, inside an outer loop that holds the list: verified once the outer loop has `CERASTES_DECREASES(3 - i)`. Without it: one `termination` "the list `h` owns may not get shorter in this loop". [I] that is the
  ordinary default measure of a loop whose invariant holds an instance, not Part C's; not checked against a base build.

## For others
- lint-owner: `$S/part-c-rows.md` (a head `unfold` is the ordinary inserted `unfold`; only its place is new: between `w_p_N := v` and the test).
- The commit needs both patches: edg-backend-b's `partc.patch` (the reader) and `il-analyst-l-c/partc-lower.patch`. Mine applies and its self-test passes without his; C programs need his.

## Counsel
None called (0 of 3).
