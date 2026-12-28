# test-mutator-d, report 2 (2026-12-27, 19:08Z): point 2, the row accounting, the joint drafts

## Outcome
**5 new tests, NOT in a992af8200** (green: 22/22 with native-ok, audited lint 10/10 clean, `--check-headers` 15100) [R logs/point2.log]: `memory/const_arr_loop_calls_holder.c` + `negative/..._keep.c`; `const_arr_member_zero_rest.c` + `negative/..._wrong.c`; `negative/const_arr_bounds_contract.c` (twin of `const_arr_table.c`). Each kills the mutant it was written for [R round7.py].
**The 15 kinds: said row by row in `rows-a.md`** (new last section). The lint refuses a one-row drop of 10; the other 5 are the call/return "flag" and "facts" (not group rows: uninitialized and bounds checks), a `__wf` structure-length assumption (fail-closed) and the `__wf` contract bound (now a test).

## Finding (fail closed, verdict unaffected): the lint refuses correct Viper
A function with a range atom over a parameter whose CONTRACT names a `const` array: verified, but the lint reports 2 or 3 problems (audited c5l and working tree) [R holderlint/v1, v2, v4]. With a structure table (newly accepted) 3; with `static const int T[3]` 2, **already so on the base build and base lint**. A read of the table in the body only, a single `reads(p->x)` atom, or no parameter: clean. No test in the tree has the shape.

## Joint drafts: `test-mutator-d/joint/tests/memory/` (generator `gen_joint.py`)
`forall_const_table.c` (static, zero-filled, array member, frozen local) with `negative/..._{wrong,vacuity}.c`; `forall_const_table_holder.c` with `negative/..._holder_wrong.c`.
All pass both modes on `frozen/join`, positives native-ok; the join tree's lint is clean on all 10 `.vpr` [R logs/joint.log, joint3.log].
Your `holder_ok.c` names `T[1].x` in its contract, so ITS Viper the join's lint refuses (the finding above); my draft reads the table in the body only.
I ran them by copying into `join-wt/tests/` and removed the copies, `build/vpr` and `vpr.lock` after.

No process of mine is left. Counsel calls: none.
