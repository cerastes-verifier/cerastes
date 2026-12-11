# test-mutator report 9 (M4.5f3 session 2, Part B): the run on b3 (the run Commit 2 rests on), 2026-12-11

**Outcome: 242 passed, 1 failed.** The one failure is a stale expectation in an il-analyst self-test case, not a tool or C-test finding. All 66 Part B files pass in both modes, F3's four programs hold their `expect:` lines exactly, and 22 of the 23 b3 self-test cases pass.

Run: `python3 scripts/run_tests.py -j 5` over `tests/memory/pred_seq_*.c` and `tests/memory/negative/pred_seq_*.c` (66), F3's four (`tests/memory/pred_loop_pair.c`, `negative/pred_loop_pair_alias.c`, `negative/pred_loop_pair_back_edge.c`, `negative/pred_loop_back_edge_two_chunks_dropped.c`) and the 23 `build/m4.5f3/s2/b3/selftest/seqb_*.vpr` cases. Timed: 02:54:29 to 03:01:27 UTC (7 min). `build/cerastes` sha c4c6acb656cd (= b3) before and after, `cerastes-fe` 8464cc95eb7d before; ps clean before (no other runner) [R: `build/m4.5f3/s2/test-mutator/run3.{start,end,out}`]. Line: "242 passed, 1 failed, 0 skipped, native-ok runs: clang 38, GCC 38".

## The one mismatch
`build/m4.5f3/s2/b3/selftest/seqb_pair_alias_fails_at_the_pair_row.vpr`: **missing error: expected assert:assertion.false @ L97**. Class: **stale expectation of the il-analyst's case (not mine to edit)**. Its header carries `// expect: error assert:assertion.false @ L97` twice (two errors, from before fix (C)); Silicon now reports exactly one error, `Assertion v_d__2 != v_e__3 || v_d__2 == null might not hold (@97.10--97.125)`, since the pair row and the counted row are one assertion [R: `run_tests.py -v` of the file]. The case's text still says "two checks"; it needs one `expect` line.

## What passes (as the commit needs)
- `pred_loop_pair_back_edge.c` (F3): both modes PASS, exactly `permission @ L76` (one error); `pred_loop_pair.c`, `pred_loop_pair_alias.c`, `pred_loop_back_edge_two_chunks_dropped.c` PASS unchanged.
- The item 10 set: `pred_seq_pair_two_nulls.c` (verified), twins `equal_not_null` (permission @ L57), `one_instance` (permission @ L57), `check_in_loop` (check @ L63), `check_after_loop` (check @ L65), `third_null_carried` (leak @ L65, pre-registered, unchanged), pins `three_instances` (permission @ L64) and `call_two_nulls`.
- The whole functions, entry-value, getter, clause, measure and pin tests all PASS in both modes, positives native-ok (clang, GCC).

## Expectations corrected after a first run this session (question 160), with their reasons
Corrections of my files, after the first run on b1 (report 3) and the second on b2 (report 7); each reason is in the file's header; each rerun alone, green:
1. `negative/pred_seq_nodes_get_sum_no_add.c`: `(void)n->value;` (a discarded member access) is refused in C++20; the line is now `if (n->value < 0) { abort(); }`. Expectation unchanged.
2. `negative/pred_seq_pair_equal_not_null.c`, 3. `negative/pred_seq_pair_one_instance.c`: front-end warning #550-D (local set but never used); an unreachable `abort()` branch on the declaration's line. Expectations unchanged.
4. `negative/pred_seq_seq_sum_no_guard.c`: three errors at L34 for one cause (two `conversion`, one `overflow`), not one: two `expect:` lines added.
5. `pred_seq_entry_ops.c` (verified): the UNSURE conjunct `2 * len(...)` refused (`conversion`, `overflow`: item 6, a length in arithmetic with no stated bound): dropped; pinned by the new `negative/pred_seq_entry_len_arith_unbounded.c`.
6. `pred_seq_loop_sum_dispose.c` and 7. its twin `negative/pred_seq_loop_sum_dispose_acc.c`: the invariant did not bound the length, so `acc`'s bound was lost (`invariant-preserved`): `cerastes_seq_len(node_values(n)) < 1000` added to the invariant.
8. `negative/pred_seq_getter_char_narrowing.c`: three consequence errors of the same cause: the twin cut to predicate, getter and `use`; the two expectations unchanged.
9. `negative/pred_seq_popn_off_by_one.c`: a second `postcondition @ L90` (after the expected `invariant-preserved @ L84`): one cause, two errors; second `expect:` added.
Revised before any run (drafts, report 4; not corrections after a run): the 16 getter content checks of `main` became helper calls (`check` errors became `precondition` at the call line); `pred_seq_clause_unequal.c` and its twin rewritten (`!= cerastes_seq_of` refused); the pins' tags written `cerastes-<tag>`; `pred_seq_reject_clause_unequal_of.c` re-expected `rejected cerastes-sequence @ L28` from the edg-backend's relay (report 6) and `pred_seq_reject_clause_concat.c` added; `pred_seq_reject_check_getter.c`'s home is Part G (item 17).
No existing test's `expect:` line was edited (F3's files, `tests/memory/pred_loop_pair*.c`, are as committed; the retired `negative/pred_loop_pair_two_nulls.c` is `rm`ed in the working tree for the orchestrator to stage).

## State
Part B in tests/: 66 files; `--check-headers` last green at 8863 of 8863 (run after report 8; no test edits since). Not done: viper_mutate and the boundary checks (on your word). No process running; nothing committed. State: `build/m4.5f3/s2/test-mutator-state.md`.
