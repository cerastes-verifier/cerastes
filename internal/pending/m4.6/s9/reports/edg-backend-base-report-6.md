# edg-backend-base report 6 (session 9): composition checks of HEAD 3ed5d389 (663 d73ea998 + 668)

S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9. Outputs in S/proof-final/. [R] = from commands I ran.

**Outcome: all five checks pass as pre-registered; no red.**

1. `vprdiff.py il-analyst-663c/regen5 il-analyst-668c/regen-q2` [R]: 12692 entries compared (all in both), 12492 identical, 200 differences, **all 200 are `heldgroup_lend_*`** (0 others; both modes, vpr and map); no entry only in either tree. (regen5 is 663's binary p5, which regenerated the 100 heldgroup tests without 668's fix.) vprdiff.txt: proof-final/vprdiff1.txt (exit 1 because vprdiff counts them as unexpected; none is outside heldgroup_lend_*).
2. The 400 `heldgroup_lend_*` files (200 entries: .vpr and .map) of `il-analyst-668c/regen-q2` against `test-mutator-668/vpr` (q's Viper) [R]: same 400 names, `cmp` of each: **400 identical, 0 differ** (proof-final/cmp2.txt).
3. `diff -rq test-mutator-663b/st5 il-analyst-668c/st2` [R]: 94 lines, **all `Only in il-analyst-668c/st2: mc_*`** (47 cases x .vpr/.map); nothing only in st5, nothing differs (proof-final/diff3.txt).
4. HEAD's lint (the session worktree's `scripts/lint_viper.py`, `git diff HEAD` on it empty; CERASTES_JOBS=1) [R]: over 316 regen-q2 files (all `*trusted_ptr_cmp*` .vpr, all `heldgroup_lend_*` .vpr, the 4 old_loop_entry) and the 103 `pe_*` and `mc_*` .vpr of st2: **"419 files clean", exit 0** (36 s; proof-final/lint.log, list lint-list.txt).
5. `python3 S/tools/wrap_run_tests.py S/frozen/q2 -j 3 -v` on `st2/mc_lend_local_assigned_lit.vpr`, `mc_lend_local_two_level_lit.vpr`, `mc_lend_local_addr_taken_lit.vpr` [R]: **PASS x3, "3 passed, 0 failed, 0 skipped"**, exit 0 (10 s; run3.log). Their expectations: `error precondition:insufficient.permission @ L121 / L114 / L127`.

Nothing of mine is running (ps checked); nothing under $W src/tests/scripts/internal/doc touched.
