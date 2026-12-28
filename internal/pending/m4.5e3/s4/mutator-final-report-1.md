# mutator-final report 1 (M4.5e3 session 4)

W = the worktree m4.5e3; S = W/build/m4.5e3/s4; X = S/f2-wt. `counsel` calls: 0. No permission denied. No commit. No source touched; tests, carrier tables and my scratch only.

## TESTS F2 FINAL 2 (frozen m3; X's `src` = m3-wt's `src`, `diff -r`)
34 files (`S/mutator-final/files3.txt`, hashes `final2.sha256`): every file of X/tests and X/doc/modules/ROOT/examples that 70400a4066 has not or that differs (checked both ways). Gone: `forall_reject_member_array_code.c` (F-3).
Every one passes in both modes on m3, over three runs: run3 (33 files, -j 5, 315 s: 100 passed, 2 failed = `unheld_wrong`), run4 (`unheld_wrong` after its correction, 2 passed), run5 (`loop_alias`, new, 2 passed).
Native-ok clang 16, GCC 16. `--check-headers` in X 15738 of 15738, 0 orphans. No count pin of `scripts/test_run_tests.py` changes. Slowest in run3 (-j 5, loaded): `forall_member_code_wrong.c` c23 41 s; none over 45 s.
(The first pass, on m2 at 18:25Z: 31 files, 98 passed, 0 failed.)

## Landed or changed in X (`git add -N`)
- From drafts: `tests/memory/forall_member_unheld.c`, `negative/forall_member_unheld_wrong.c` (il-analyst-l4), `forall_member_chain_wrong.c`, `_alias_wrong.c`, `_app_loop_wrong.c` (mutator-carriers).
- `_app_loop_wrong.c`: a second function, pm/appu.c's `inloop` (`uninitialized @ L49`). The two are NOT one: the draft holds the callee's quantified clause, `inloop` the flag rows.
- `_two_clauses_wrong.c` (pm/pres.c `two`, `lost`), `_post_past_wrong.c` (the lane's two candidates, `permission @ L24`, `L35`).
- `_two_arrays_wrong.c` SPLIT: the `check` alone; the loop is `_two_arrays_loop_wrong.c`; arrays of 2 for 4. One run at a time, load ~110: 13/10 s and 16/12 s (before the split: 78/46 s alone, 164/90 s in the pass).
- `_unheld_wrong.c`: `none_held` (x1), `caller_none` (x2), `sibling_other` (x3). One correction: `caller_none` also gives `lifetime @ L99` (the caller holds nothing, so `p` is not known alive; x2.m2.out prints it too).
- `_loop_alias_wrong.c` (new, L3's carrier; `[[maybe_unused]]` on `p` added after a front-end warning, the expected line as pre-registered).
- Not written: a test of the residual exit 3 (a body false only at i != 0, and M-R's formal with no atom): the harness cannot expect exit 3 (tests/README.md, verify tests). For the notes.

## CARRIERS F2 FINAL (`S/carriers-f2.md`, rewritten; `S/carriers-f3.md`, corrected)
Lint blob 12acfe9ad4, each text alone; every unplanted text clean. Refused, so no limit: l3a-f, l4a-d, l8a, l8b, p4, p5 (post-state rows), F3's `l2_past`, `l2_struct_past`.
Lint-clean with a must-fail that loses its row: L1 (l6d, l7a-c), L2 (l9a, p3), L3 (l3), L4 (l1a-e), L8 (l2a, l2b), L9 (l6a-c), L10 (p1, p2), L11 (l11). L5, L6: no verdict depends, no carrier possible.

## For the orchestrator
1. **A lint-clean plant that lint-owner3's final list does not name**: `l5a` (an application's interval over a member array part, one element wider, in the permission row). Audit ML half 1 item 4 says a member array's end was already asked; not in
   this row. Fails closed as to verdicts: `precondition @ L52` stands where `permission @ L52` was. `pure_member_contract_wrong.c` holds it. Add to item 11's list, or a lint rule.
2. **L1's sentence "Silicon's own precondition stands behind" is false for a `check`'s row**: l7a (the read replaced by the dummy) loses `check @ L25` with nothing in its place; `_chain_wrong.c` holds it.
3. L2's flag rows do have something behind them, unlike Audit ML's reading: the run ends in an unmapped `application.precondition` (exit 3), so no wrong program verifies.
4. X's doc pages are old, so `check_doc_examples.py` in X would report orphans; W's pages are yours (not run by me).

## Not run
`check.sh`, the lint suites, the lint over the whole vpr of the pass, `viper_mutate.py`, mutator-carriers' m1 plants again on Silicon (their Silicon verdicts are m1's; only the lint verdicts are new), c++20 plants but p1-p3.
My processes are stopped.
