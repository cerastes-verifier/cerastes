# test-mutator-c report 2 (S14 session 2): Commit 3's later tests on frozen f3, and the K2 mutation lane on frozen f2

[R] = from output of this session; [I] = inferred. `c/` = build/s14/s2/test-mutator-c/, `lane/` = build/s14/s2/test-mutator-b/lane/.

## Outcome
- Commit 3's tests are green on f3, both modes. 17 new test files stand in `$W/tests/memory{,/negative}`.
- Lane: every K2 row of record items 5 to 7 and 12 is killed by a named test, or listed with its reason. Two guards had no test (the link row, the `w_r` conjunct of the give-back); each has one now and its mutant dies. Neither showed a source defect.

## Part 1: tests since report 1
New files (all new; no committed expect line touched):
- `memory/`: pred_walk_clause_guarded_{or,and,when}.c, pred_walk_for_step.c, pred_walk_clause_folded_constant.c, pred_walk_inner_not_run.c
- `memory/negative/` (expect lines):
  - pred_walk_clause_guarded_{or,and}_overflow.c: invariant-entry L38
  - pred_walk_clause_guarded_when_overflow.c: invariant-preserved L39, fold L47
  - pred_walk_for_step_unopened.c: permission L39
  - pred_walk_clause_folded_constant_false.c: invariant-entry L38, invariant-preserved L38
  - pred_walk_reject_keeps_{zero_divisor L38, constant_shift_count L30, constant_shift_negative L30, constant_index_negative L37}.c: rejected cerastes-unsupported_annotation
  - pred_walk_limit_two_nodes_to_end.c: leak L49
  - pred_walk_inner_not_run_post.c: postcondition L57
- Comment lines only in `memory/verifast/push_all.c` (Audit P should-fix 1 and note 10; 168 lines as before).

Runs on f3 (`c/wt3`, frozen/f3, sha256 as its SHA256SUMS):
- [R] The guarded, for-step, folded-constant, zero-divisor tests, `pred_walk_count_when_weak.c`, `pred_walk_clause_negated_guards*`, `push_all.c` and every `rejected` test of Commit 3 and 4 (32 files): 94 passed, 2 failed (`c/run5.log`). The 2 were folded_constant_false (c23, c++20): see below. After its repair, with limit_two_nodes: 4 passed (`run6.log`). The three constant refusals: 6 passed (`run7.log`), each message read and naming its own cause. The inner_not_run pair: 12 passed (`run8.log`). Longest run 27 s.
- [R] Regeneration of the 115 sources of Commit 3 and 4 on f2 and on f3 (`c/regen-f2`, `regen-f3`): the only existing file whose Viper differs is `negative/pred_walk_count_when_weak.c` (run). The folded_constant pair has Viper on f3 only. No other test needed a rerun.

**Three expectations that differ from what was drafted** (each in a file new today, its header says so):
1. guarded_when_overflow (from RF's w_oo_bad): two rows, the clause (L39) and the give-back's first condition at the loop's closing brace (L47). One cause.
2. folded_constant_false (edg-backend-c's draft had invariant-entry only): the false `then` also fails when an iteration ends. Record item 12 has both rows.
3. for_step_unopened and limit_two_nodes came out as predicted.

**Found on the way, a limit already listed:** my first form of inner_not_run (a list that may hold nodes, an inner walk over the suffix, both `CERASTES_KEEPS()`) ends in `leak` at the inner loop's closing brace on a correct program ("an iteration of the loop around this one may end while it still owns the list `u`"). [I] This is question 1423 (two walks of one shape). The pages' wording of 1423 should cover a suffix walk with `()`, the commonest way to meet it.

## Part 2: the lane (frozen f2, 70 tests: 26 verified, 44 error; base of every case as expected)
[R] `lane/walk-mutants.summary`, `k2drop.txt`, `analysis.txt`, `rowdrop.txt`; `c/k2table.txt`, `c/gdrop.txt`.
326 walk mutants: 221 killed, 105 survivors, 0 invalid. 264 K2 mutants: 78 killed, 186 survivors, 0 invalid.

### By row
Names are without the `pred_walk_` prefix.

| item | row or unit (K2) | mutant: killed/all | killed by (named) | survivors, and why |
|---|---|---|---|---|
| 5 | link row | link row dropped: 0/52 in the lane; 1/1 on the new test | `limit_two_nodes_to_end` (the mutant verifies) | 52: no lane test needs it. `count_two_nodes` fails at it, but without it the token row reports `leak` on the same line |
| 5 | the step's `if` block (link row, `package`, script) | step dropped: 77/86 | every verified test with a step (34/34), e.g. `count`, `push_all`, `nested` | 9, all must-fail tests whose error stays |
| 5 | the `else` package | 4/93 | `ghost_stays_put`, `_fact`, `_jump`, `_null` | 89: no ghost changes while the cursor stays [I] |
| 5 | `w_g := w_n` | 71/93 (verified 31/36) | e.g. `count`, `two`, `contents`, `nested` | 22: 13 sites before a `break`/`return` that leaves with the cursor where it was; 9 at the back edge of must-fail tests whose error stays [R: place; I: reason] |
| 5 | `w_c := v` at a jump | 4/4 | `return`, `return_post` | none |
| 6 | own-shape row at the back edge | no lane class | fixture `s14f_walk_own_back_edge_fail` | the fixture shows that Silicon reports the row; that the row is emitted is the lint's (record item 13), not checked by me |
| 6 | K2 row `w_r ==> perm(W) == none` | row dropped: 4/4 | `drop_empty`, `drop_rest`, `nested_drop`, `limit_same_shape` | none |
| 6 | wand backstop `:: false` | no lane class | fixture `s14f_walk_end_row_fail` | as for the own-shape row |
| 6 | wrapper row | no lane class | fixture `s14f_walk_wrapper_row_fail` | as above |
| 7 | the give-back block | dropped: 82/93 (verified 36/37) | e.g. `count`, `push_all`, `return`, `two` | 1 verified: `if_return`'s block behind `assert false` (dead code). 10 must-fail tests whose error stays |
| 7 | the give-back's place | moved: 58/91 | the same | 8 verified: 7 move over one statement that needs nothing of the list (the dropped block is killed), 1 is the dead block. 25 must-fail |
| 7 | liveness row | no lane class | fixture `s14f_walk_giveback_liveness_fail` | as for the fixtures above |
| 7 | WHEN row | 3/78 | `count_when_never`, `getter_pointer_when`, `push_all_when_given_back` (and now `clause_guarded_when_overflow`) | 75: the condition holds there |
| 7 | guard conjunct `perm(P(w_c)) >= write` | 5/89 | `drop_empty`, `drop_rest`, `nested_drop`, `break_open`, `nested_break_open` | 84: the instance is held there |
| 7 | guard conjunct `w_r` | 0/89 in the lane; killed on the new test | `inner_not_run` (the mutant ends in the internal error of question 1417) | 89: where the walk did not run no wand of the shape has both ends null. `nested.c` names 1417 in its header but does not exercise the conjunct |
| 12 | entry `package` (invariant-entry) | a statement, not droppable | fails there: `count_entry_fact`, `getter_bool_fact`, `clause_guarded_{or,and}_overflow`, `clause_folded_constant_false` | |
| 12 | step `package` (invariant-preserved) | " | `count_step_fact`, `callback_fact`, `contents_order` | |
| 12 | `else` package | " | `ghost_stays_put_{fact,jump,null}` | |
| 12 | script `apply` (invariant-preserved) | " | `count_when_weak`, `getter_name_not`, `clause_guarded_when_overflow`; the `else`'s: `ghost_stays_put_jump` | |
| 12 | script `fold`, assertion.false (marked) | " | `count_no_when` | |
| 12 | script `fold`, insufficient.permission (marked) | " | `count_node_consumed` | |
| 12 | the other script and give-back lines (`internal`) | " | none, by design | no program reaches them |

Not in the table: item 3's `invariant w_g == expression` has no test that fails at it ([I] it cannot fail while the step writes `w_g := w_n`; the ghost-update mutants are its check). K2 has no step-liveness row (Audit F finding 4).

The lane's list was made at 10:59, before the 17 new files; the two mutants of the new tests were run by hand (`c/two.jsonl`, `c/gdrop1.py`). The conjunct mutants are mine (`c/gdrop.py`), not a class of `viper_mutate.py`; I changed no script of the project.

## Counsel, processes
No counsel calls. No process of mine is left. Git worktrees to remove at the close: `build/s14/s2/test-mutator-c/wt` and `wt3`. Heavy scratch: `c/regen-f2`, `regen-f3`.
