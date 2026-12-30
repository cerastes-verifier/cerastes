# Audit Q, report 1 (S19 session 1, record 0086 items 6 to 9; snapshot refs/tmp/s19-s1-b2 against a1)

Paths: S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1, A = S/audit-q. Source lines are those of S/b2-wt.

**VERDICT: no blocking issue found. No wrong program came out as "verified" because of a position this diff opens.** 264 wrong runs on b2 (C23, C++20, and with a declared predicate) ended
in exit 1; the only ones that verify are in issue 8 (older semantics) or are probe mistakes (last section). All queued runs finished; nothing of mine is left on the lane.

BLOCKING: none.

SHOULD FIX
1. A quantifier written in the invariant of a `do ... while (0)` misses the refusals a `check` has, although it is lowered as a check (`cmode_` None, `fq_check_rows`).
   Places: src/backend/encode.cpp:39467 passes `cx_.check_clause` to `forall_loop_body_ok`, false there; src/vir/check.cpp:9116 and :9169 test `in_check_` alone.
   (a) Pointer elements (`a[i] != NULL` over `int *b[2]`): accepted; a `check` refuses it (`unsupported_annotation`, M8). The lowering then prints `perm(lvloc(..)).lv` under a `forall`, which
       lint_viper refuses ("the body holds `acc`, `perm`, .."). A dropped refusal, not a wrong proof: the 16 wrong do-once programs of this form that ran fail (dead, freed or unheld elements with `lifetime`, others with `uninitialized` or the claim).
   (b) A read at no index of the quantified variable (`a[i] >= a[0]`): exit 3 "internal inconsistency", where a `check` gives exit 2.
   a1 and the base refuse both (exit 2, "in the invariant of a do while(0) loop"). Fix: one flag "check or do-once invariant" at the three places, and a rejection test for each form.
   Repeat: A/refuse.sh A/p6/w_ptrnn_top_once.c c23 A/x7 b2 (then a1, base), the same with w_unidx_top_once.c; lint: python3 scripts/lint_viper.py A/x6/w_ptrnn_left_once.c23.vpr.
2. Texts that are now wrong: include/cerastes.h:113-114 (user-visible) still says that in a loop invariant or a `check` the quantifier stands "only as a top-level `&&` conjunct"; the checker's messages at
   src/vir/check.cpp:9589 and :9599 still name the do-while(0) invariant, `||` and `?:` as refused, and M4.8.

NOTES
3. Record item 8 (c) promises more than is built: in a do-while(0) invariant a quantifier over members (`a[i].x`), and one with an argument that reads memory (`*np`), stays refused (exit 2). Fail closed. The text for `*np` says it may stand "in a loop invariant". Say so in the record and the page.
4. A loop invariant `c > 0 || cerastes_forall(nonneg, b, *np)`, `np` not owned: exit 3 (`insufficient.permission` at an assert), not a `permission` error. Fail closed. Older: the top-level form ends in exit 3 on a1 too, and so does `*np` without a quantifier (audq-14).
5. The record's question on the ten places that write conditions but not statements: by reading, no row with statements reaches them. Seven are lowered in mode Inv or Wf (36505, 36561, 36609, 36685; 43438, 43682, 43759), where no application or quantifier makes a statement row; 40126 and 40156 take closed
   constants; 36884 (loop condition, mode None) cannot hold an application, the front end refuses it (`spec_call_in_code`, probes w_loop_cond_pure_*). A call would be an effect, which `pure_full` reports.
6. Item 9's half on the measure has no program: an application other than a getter in a `decreases` is refused (w_once_meas_*, exit 2).
7. The snapshot's self-tests have no must-fail case for the unguarded permission rows, for question 2229's guard, or for item 9's rows. Drafts exist outside it (S/tests-b: forall_guard_reads_*, forall_and_under_or_*, do_while_pure_read_dangling); they must land with the commit. I did not run them.

OLDER, does not block
8. A loop invariant `a[i] != NULL` over an element that points to a dead or freed object verifies. The top-level form does so on b2, and base and a1 print the identical Viper for it (A/e). The new positions (`c > 0 || ..`, `.. || c > 0`) inherit it: 6 probes verify that a1 refuses. The scalar form (`p != NULL`, `p` dead) verifies as well, with the same Viper on all three. By record 0037 item 12
   `==` in an annotation is identity, so the claim is true in the model; I count it as older semantics. The orchestrator may see it differently.

WHAT I CHECKED, by the brief's list
- Rows and guards: unheld, freed, dead, uninitialized, past the bound, overflow, division by zero, wrong claim, on the left (also where the right side holds), on the right and in arms, over `check`, loop invariant and do-once. All that ran fail in the expected category. Under a guard that reads memory the two permission rows stand without `*p == 0`, all others under it (text, A/x10/w_chk_heapguard_unowned.c23.vpr), and both programs fail.
- Negative positions: 23 forms (`!`, `!!`, `==`, `!=`, `&`, `^`, `+`, casts, comma, conditions, both sides, `<`) in a `check`, a loop invariant and a do-once, 3 measures, `CERASTES_KEEPS`, atoms, instances and blocks on the right, a `pure` `requires`: every one exit 2 in C23; the 23 forms, measures, atoms and `pure` cases also in C++20.
- Claim as hypothesis: later clauses, `check` after `check`, do-once clauses after a quantifier: fail. do-once left by `break`, `return`, `continue`: fail at entry.
- Item 9: freed, dead, unheld pointer in an application: `lifetime`.
- Item 7: 0-index, `*a`, `0[a]`, `a[n - 1]`, a cast index, `*(a + 0)`, through a local, a conditional, a member array, a global, a second pointer parameter: all exit 2 (some by an older rule). Right programs it might have lost (`a != NULL`, `a == p`, two arrays): not refused, 7 of 8 verify on b2, 4 of 4 run on a1.
- Item 6: offset, conditional and swapped arguments: right ones verify, wrong ones fail with `precondition` (audq-11). a1: exit 3 for the offset and the swap.
- `ensures` of ordinary and `pure` functions, callers, function types: right ones verify, wrong ones fail.
- Part A's three changes (lower.cpp 22878, 23161-23203, 25042-25052): read; notes 4 and 6 only keep more text or more terms. No issue.
- No `inhale`, `assume` or axiom is added by the diff.

REPRODUCED: a1's and b2's regenerated files are identical but for MANIFEST and the lock file (`diff -rq S/a1/vpr S/q4/vpr`; I did not regenerate). Self-test: 6260 lowering, 2022 rejection cases, 0 problems, its 12520 files equal to S/q4/st.
MODES: for 250 of 272 probes the C23 and C++20 Viper are the same text once `(x ? 1 : 0) != 0` is taken away (`python3 A/modecmp.py A/x10`); the other 22 initialize an array of pointers. In Silicon: 49 C++20 runs (audq-4) and
25 with a declared predicate (`--exhaleMode=2`, audq-15), outcomes as in C23. (The `_pred` runs of audq-4 do not count: their predicate is used by nothing and is not emitted; the `_dpred` ones of audq-15 emit it.)
RUNS: S/tools/lane_run.sh fetch audq-{1,2,3,4,6,7,8a,8b,9a,9b,10,11,12a,12b,13,13a,14,15} (8a, 9a, 13a, 14 on a1, the rest on b2); A/status.sh prints every outcome that is not the expected one. Probes: A/p1 to p8, A/in9 to in15.

PROBE MISTAKES, no finding: w_req_left_right_row and w_right_row_older (exit 0) only declare a function that nothing calls, and such a contract is not checked, on a1 either (the form with a body and the one with a call fail, `division-by-zero`);
r_call_swapped, r_call_through_off and r_req_left_call lack an `ensures` or the clause their contract needs (r_thr_off, r_thr_swap and r_req_left_call2 replace them and verify); r_ptrnn_param_once is the form of issue 1 (a); w_chk_freed_or, w_ft_left_ens and w_mem_ens_left_uninit are refused forms.

NOT READ, NOT RUN: the lint, the docs, the test drafts, the self-test cases beyond their list; the regeneration itself; check.sh, run_tests.py. The time box was passed by about 20 minutes, waiting for slots.
