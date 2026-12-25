# il-analyst-v-c report 1: the depth of folds in a function with a kept walk (question 1420)

**Outcome: the change as worded (counsel report 2, "a definition of the cursor inside the walk counts nothing") is WRONG: two correct programs that verify on k1 fail with it. `depth.patch` carries one more condition, "where the walk moves its cursor at most once on any path through one iteration", and with it every outcome I ran equals k1's. The gain is modest (none to about 30 %); the three slowest must-fail twins do not change at all.** The rule text is therefore not what counsel approved: its own condition says the question goes back to it.

All marks [R] unless [I]. Paths under `$S` = `.claude/worktrees/s14/build/s14/s1`, `D` = `$S/il-analyst-v-c`.

## 1. Counterexample to the plain change (`D/probes/`, `D/run/p-naive`, `p-k1b`, `p-new`)
| Program | k1 | plain change | patch |
|---|---|---|---|
| `comeback_list.c`: `x = p->next; p = x; if (p->next) { p = p->next; int y = p->value; p = x; }` | verified | `permission` @ L37 ("without holding the list `p->next` owns: cerastes folds one node back") | verified |
| `comeback_tree.c`: `l = t->left; t = t->right; if (t) t->value = 0; t = l;` | verified | `leak` @ L31 ("... without holding the tree `t->right` owns") | verified |
Reason: the cursor moves twice in one iteration (passing one node net, `v = x` brings it back) and leaves a node open that is neither `w_p` nor `v` and has no opener but the cursor. Counsel's Q3 "at most two nodes" holds only for one move.

## 2. The patch (`D/depth.patch`, against k1; `vir.cpp` and a comment in `vir.h`; `git apply --check` passes on $W as it is now, not built there)
In `OpenerWalk::stmt`, a loop for which `vir::kept_walk` answers AND `moves(body) + moves(step) <= 1` adds its cursor to `freeing.back()`. `moves`: the most `Assign`s to the cursor on one path; an `If` takes its larger arm, everything else is summed (a `switch`'s arms too). Positive identification: both conditions or today's count.
- [I] Complete: with one move the cursor opens `w_p` (the step closes it) and `v` (folded before the step) only; every chain and local is counted as before.
- No soundness content: `open_nodes` reaches `fold_depth` alone (counsel report 2 Q1).
- Suggested words for 0073 item 17 "Openers": "a definition of the cursor of a kept walk, inside that walk's body or step, counts nothing where no path through one iteration assigns the cursor twice". Counsel's condition 3 (0077 "Amends" + item 17; `internal/encoding.md` at 2520 ff.) stands; not written by me.

## 3. Correctness runs (c23 only; c++20 not run)
- **K positives: all 37 verify** (33 in `D/run/k-new`, 4 slow in `D/run/timing`). All 37 have changed Viper.
- **K negatives:** 35 changed: 34 give exactly their header's multiset (`D/cmpexp.py`: 67 logs, 0 differ, positives included), `child_payload_unset` `leak` @ L33 as header. 20 have byte-identical Viper (not rerun); 6 are rejected programs with no Viper.
- **Briefing's forms** (all same outcome as k1): (a) `a_read_before_after` verified; (b) `b_chain_left_go_right` verified (96 -> 83 s); (c) `c_read_next_first` verified; (d) `d_nested` verified (72 -> 71 s); (e) `e_break_then_chain` verified; (f) `f_two_walks` verified; `before_walk_open` verified.
- **Coordinator's forms:** `g_left_left` and `i_break_left_open` as TREES: no verdict, over 300 s on k1 and on the patch. Their LIST forms `g2_next_next`, `i2_break_next_open`: verified on both. `h_copy_inner`: the same two errors on both (`leak`, `permission`, both @ L36).
- **Part C** (c1 against c1 + `depth.patch`, tree `$S/il-analyst-v-c-c1`): `partc_next_open`, `partc_comeback`: verified on both.
- **Planning programs:** 15 of 20 change; same verdict and error list on both (`c1_dropfree` leak@16, `n2_pairs` termination@15, `r1_spin` termination@14, `r4_append_early` leak@23, 11 verify).
- **Table T-K:** the three programs keep their whole multiset (`leak` @ L26, L25, L50).

## 4. Two-node twins: error lists on k1 -> patch
| Twin | k1 | patch |
|---|---|---|
| `same_cursor_two` | leak@38 | leak@38 |
| `nested_twice_two` | leak@37 | identical Viper (run: leak@37) |
| `tree_search_two_down` | leak@32 | identical Viper (leak@32) |
| `two_before_break` / `two_before_return` / `two_per_iteration` | leak@27 / 25 / 49 | identical Viper |
| `in_walk_two_below`, `inner_walk_return_two`, `tree_two_down` | leak (test-mutator-b report 3, `--timeout=1500`) | identical Viper, not rerun |
Also the same on both: `cycle_after`, `cycle_then_loop`, `later_return_cycle`, `limit_cut_spare_empty`, `tree_subtree_lost`, `two_lists_freed`.
No second `leak` anywhere: a two-node step moves twice, so keeps today's count.

## 5. Self-test (measured at k1's tree) and regeneration
| Case | `fail_only` count, index: k1 -> patch |
|---|---|
| `listpc_walk_keeps_the_list` | 33U, 32U -> 20U, 19U |
| `listpc_walk_with_two_nodes_open` | 46U, 45U -> 33U, 32U |
| `s14k_walk_freed_cursor` (a third, not T-K) | 28U, 1U -> 15U, 1U |
- With the three: 5295 + 1642, 0 problems. Direct Silicon on the three files, k1 and patch: one error each, the same assertion.
- `D/depth-selftest.patch` is those numbers, rebased to apply to $W now (`--check` passes). $W has k1-cases.patch since: not built or run there, re-run the self-test.
- **Regeneration:** of 16088 files, 6 `.vpr` and their 6 maps differ: the three T-K programs, both modes. `D/proof.py`: each new `.vpr` is k1's with 24 nested blocks in all (4 a file) deleted and nothing added; maps equal but for the deleted rows, the numbering and two texts ("the open nodes" -> "one node"; a held row ending "owns" gains the one-node advice). This is step 2 of counsel's two-step proof; step 1 is not mine.

## 6. Times (c23, ONE run at a time, `--timeout=1200`; `D/run/timing`, `uptime.txt`: load 5 to 22 from others, 4 java of others at one start)
| File | depth [I] | Viper lines | k1 s | patch s |
|---|---|---|---|---|
| `a3_tree` | | 1929 -> 417 | 14.0 (15.7) | 9.6 (10.4) |
| `tree_search` (2 at a time) | 3 -> 1 | 1929 -> 417 | 13.8 | 10.4 |
| `tree_left_value` | 3 -> 2 | 1128 -> 568 | 52.5 | 56.4 |
| `child_payload_set` | 3 -> 2 | 1499 -> 759 | 203 | 194 |
| `in_walk_other_subtree` | 4 -> 2 | 3972 -> 948 | 118 | 85 |
| `return_in_inner_walk` | 4 -> 2 | 6940 -> 1564 | 119 | 87 |
| neg `child_payload_unset` | 3 -> 2 | 1493 -> 753 | 282 | 241 |
| neg `in_walk_two_below`, `inner_walk_return_two`, `tree_two_down` | unchanged | identical | 558, 333, 451 (test-mutator-b, 3 at a time) | same file |
So 1420 does not make K's slow tree negatives fit 300 s.

## 7. The rest of the cost
- Measured: halving the Viper bought nothing on `tree_left_value` and 5 % on `child_payload_set`. The deleted nested blocks are mostly cheap.
- [I], unmeasured: the cost is paths. A two-link hand-over is a run of `if`s Silicon cannot decide (two empty-instance folds, two nested blocks), with chain-`unfold` guards and `&&` conditions of the source before them; each splits the path, and they multiply. The next measurement would be a reduced two-link file, one `if` removed at a time.
- **Seen on the way, not part of 1420, not checked against the listed limits:** a walk that WRITES the node it has just moved to (`p = p->next; if (p != NULL) p->value = 1;`) is `termination` on k1 ("the list `p` owns may not get shorter in this loop", first version of `a_read_before_after.c`); so is a write two below. Fails closed; an ordinary way to write a loop. Worth a pin or a line in 0077.

## Not run
c++20 of K and the probes; the harness (`run_tests.py`), the lint on the new Viper, `viper_mutate.py`, `check.sh`, a build of the patch in $W.

## Counsel calls: none. Processes: none of mine left (a waiter for this file seen in `pgrep` is not mine and was left).
Left for cleanup: the detached worktrees `$S/il-analyst-v-c-wt`, `$S/il-analyst-v-c-c1`; binaries `D/new`, `D/naive`, `D/newc`.
