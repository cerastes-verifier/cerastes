# Re-read L-2 report (M4.5f5 session 2): the fixes after Audits L and LL (SNAP ff6f944c; src/tests vs 97ec6a3f,
# scripts vs b1c0fe16)
(saved by the orchestrator from the auditor's hand-back, in substance; auditor a1d1d9eef0e9dd556, Fable; probes, logs
and kept Viper in /tmp/claude-1000/s/480463328446/scratchpad/rr2/)

About 30 minutes; read-only; no advisor call; no process left; audit binaries cmp-identical to b4L/bin.

## Verdict
**No blocking issue: no wrong program verifies.** The gate is complete for every nested shape tried, the outermost
loop keeps its place, the lint fix refuses the two temporaries and passes every real form linted, and every changed
test's rows reproduce in both modes. One should-fix (test strength), notes.

## Issues
1. Should fix (test strength; no expect line involved): `negative/own_list_loop_ordinary_copy_read_freed.c:4` says it
   pins item 13 (the alias guards), but its loop does not load `s->head`: no place (0 `kl_lb_`; Viper cmp-identical on
   bB and b4L): it pins the baseline; its twin `own_list_loop_ordinary_loads_head_alias.c` verifies on Commit 2's
   binary too (0 `kl_lb_` there, 4 on b4L). A failing program with the guards: rr2/c/a1_copy_freed_loop_loads.c (4
   `kl_lb_`; one `lifetime` at the use of `n`, L36). Reword the header or add the a1 shape.
2. Note: `own_tree_loop_ordinary_two_link_leaves.c:4`'s first clause is stale (the expect line reproduces).
3. Note (Audit L issue 2, not new): the after-first-run corrections of frees_head, stores_head, frees_root,
   two_link_leaves reproduce on b4L in both modes; each fails closed; their acceptance is to be stated.
4. Note (a new sound combination, unpinned in C): m7_inner_uses_copy.c (outer `h = s->head`, inner compares `h` with
   NULL) verifies on b4L, `lifetime` on bB; `CERASTES_CHECK(0)` in the inner loop reported; `free(h)`/`h->value` in the
   inner loop refused at the loop (as bB); lint clean.
5. Note: n10b (outer `for (; i < k && s->head != NULL; i++)`, inner loads): bB reports L20 only, b4L L25 only (read as
   the first failure hiding the later one on bB; not confirmed); neither verifies.
6. Note: the new root rule `v_[\w$']*__[0-9]+` (lint_viper.py:7222) is a VIR local's name class (lower.cpp:95), not
   strictly a C local; regenerated item-14 files hold `v_t_x2d_x3eleft__N` (reader-made); fail closed either way.
7. Note (coverage): the outer loop keeping its place in a nested shape has no C must-verify (the self-test case pins
   it); rr2/c/n11_inner_no_load.c (outer loads, inner only counts) verifies on b4L and is lint clean.

## Answers
(1) No nested loop can get a place: `loop()` (lower.cpp:25579) is the only emitter of a Viper `while`; the push at
:25606 has two exits, both popping (:25621, :27781); both `held_keys` callers are inside `loop()`; a backward `goto`
is rejected. Probes on b4L and bB (c23), every nested shape with exactly one `kl_lb_ :=` (the outermost loop's) and 0
on bB: n1 `for` in `while`, n2 loop in `if` in loop, n4 loop in a do-once in a loop, n5 second inner loop after a
`break`, n6 loop in `switch` in loop, n7 outer `do ... while`, n8 only the inner loads, n9 triple nesting: each
`lifetime` at the inner (innermost) load on b4L, inner and outer on bB; n10 (outer `for` with `s->head == NULL` in its
condition): verified (the inner load's row trivially true; one place). Not nested, place kept: n3 (a loop in a
`do ... while (0)` block), n5b (a second top-level loop): verified, lint clean. Mixed (outer place, inner without):
m1 inner `free(s->head)` 7 rows, m2 `s->head = NULL` 4 rows, m4 free after an inner loop 6 rows, m6/m8/m9 refused at
the loop, all the same on both binaries. Vacuity v1-v3 reported.
(2) The outermost loop keeps exactly its place: diff -rq b3L2/vpr b4L/vpr: only MANIFEST, .regen.lock and the nested
test's 4 files; b3L/selftest vs b4L/selftest: only the two new cases; loads_head, loads_head_alias, loads_root verify
on b4L in both modes; Silicon on the two new self-test cases matches their headers.
(3) The lint fix: q4_temp_t0_full/t1_full: 1 problem each at 274; all 51 fixtures clean; the 80 regenerated b4L loop
files holding a fold over a loaded leaf clean; the nested test and 10 probes clean; across b4L/vpr such folds' roots
are only `p_x__N`, `res`, `v_x__N`.
(4) Every changed test reproduces on b4L in both modes (copy_read_freed `lifetime` @40, same on bB; frees_head 3
invalid-free @31, 2 permission @34, leak @35; local_holder `lifetime` @37, a baseline pin; nested `lifetime` @31 only
(bB @31 and @35); stores_head 2 permission @31, leak @32; two_link_leaves_pair `lifetime` @28, a baseline pin;
predicate_reads_site_leaf rejected @37; tree holder_not_disposed leak @62; frees_root 3 invalid-free @33, 2 permission
@36, leak @37; tree two_link_leaves rejected @24; tree holder_per_iteration verified); the nested pin matches the
amended item 13.
Other: no inhale/assume/axiom added; the lower.cpp change only removes places.
Not run: run_tests.py on the changed tests; viper_mutate; the lint suites; the self-test re-run; the whole-regeneration
lint. Not determined: whether a reader-made local can be a hand-over root inside a loop (fail closed either way); n10b's
cause on bB.
