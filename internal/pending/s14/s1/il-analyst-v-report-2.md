# il-analyst-V, report 2: table T-K (gate)

**Outcome: the gate passes.** No must-verify program has a K1 loop, and no `expect:` line is to be feared. `kept_walk` names exactly the
three files of the plan in `tests/`, `tests/long/` and the doc examples, plus two VIR self-test cases; all five expect `leak`. K2: none.
(The verdicts under the new lowering are not run: it is not built. [I])

## Table T-K
| Loop (K1, `kept`) | Function | `expect:` today | Under record 0077 [I] |
|---|---|---|---|
| tests/memory/negative/own_list_loop_walk_keeps.c, loop L22 | `nodes_last` | `error leak @ L26`, c23 and c++20 | the list is never taken: one `leak` at the closing brace (K1 row) |
| tests/memory/negative/own_list_loop_dispose_drop_node.c, L22 | `nodes_dispose_drop` | `error leak @ L25`, both | the same (no `ensures`, nothing frees) |
| tests/memory/negative/pred_place_loop_owning_framed_leak.c, L47 | `f` | `error leak @ L50`, both | the same (a fresh node, never freed or handed on) |
| self-test `listpc_walk_keeps_the_list` (selftest_cases55.inc:418, mode 7) | `walk` | `fail_only("leak", ...)` | the same |
| self-test `listpc_walk_with_two_nodes_open` (:424, mode 8) | `walk2` | `fail_only("leak", ...)` | see "For il-analyst-L" 2 |

- The three source programs read [R: the files]: each walks, and nothing after the loop takes the list. `spikes.md`'s `c1_dropfree.fail_leak_at_loop`
  measured one error for this shape.
- K2 (no clause exists yet): the advanced cursors over a user's predicate answer `predicate` (dispose loops and the like) or `cursor` /
  `instances`; none is named.

## Near misses: one node instance or more, the cursor assigned, not kept (all lowered as today)
| Excluding condition | Rows | Three of them |
|---|---|---|
| `call` (the loop frees or hands over) | 253 | own_deep_backedge_second_released.c:18; own_list_loop_backedge_open_drop_rest.c:23; doc .../memory/owning_list.c:28 |
| `instances` (two or more) | 8 (node=1) | own_list_loop_two_instances_written.c:23; own_tree_loop_back_edge_same.c:23; own_list_limit_loop_list_beside_user_instance.c:42 |
| `assignment` (another way of advancing) | 3 | own_list_loop_dispose_upto_drops_rest.c:35; own_via_loop_peek_skip.c:21; own_via_switch_loop_skip.c:21 |
| `assigned_in_inner_loop` | 2 (only two) | own_list_loop_nested_outer_holds.c:24; own_list_loop_nested_outer_implied_no_progress.c:23 |
| `mutual` | 1 (only one) | own_nodes_limit_loop_calls_cycle.c:29 |
Two of these are must-verify programs (`..._two_instances_written.c`, `..._nested_outer_holds.c`): excluded, so their Viper stays. Every file in
the `call` group calls `free` somewhere [R: grep]; the callee of each excluded loop was not printed.
Counts of every answer over the corpus (distinct file, line, function, answer): `il-analyst-v/tk/summary.txt`.

## What was run [R]
- Side tree `il-analyst-v-wt` at 97d618213d (without Commit Q), with `kept_walk` and a temporary print at the head of `check_program`.
- `regen_vpr.py --only tests tests/long doc/modules/ROOT/examples -j 8`: 16082 files expected, 16082 written, 0 missing (737 s); 9978 rows.
- The 43 sources under `scripts/testdata/` through the hook: 43 `.vpr` written, no kept walk.
- `cerastes-vir-selftest`: 5282 lowering cases, 0 problems; 2744 rows.
- **Not covered:** a program the reader refuses never reaches `check_program` (no Viper either way); Commit Q's new or changed tests (not at HEAD).
  Silicon was not run. The print is removed from the side tree.

## For il-analyst-L and the orchestrator
1. Both self-test cases are K1 loops: their Viper changes with Commit 1, and `check_program` will refuse them (and any new kept case) unless the
   self-test's path calls `vir::place_give_backs` first. Simplest: the Kit calls it before every `check_program` (a no-op without a kept walk).
2. `walk2` is named `kept`: the body opens `n` and `next` and then `n = next`, so item 5's blocks close `next` and one node is passed. Its
   `leak` should stay (the K1 row), but its title ("two nodes are open at the back edge") no longer says why. Check its row when the lowering stands.
3. T-K's print found no rule change to make.

**Side tree state:** `kept_walk`, `kept_walks`, `KeptReject`, `kept_reject_name` in `src/vir/vir.h` and `vir.cpp` (518 lines added); compiles clean.
Next: `place_give_backs`, `check.cpp`, `lowered.h`, `lowered.cpp`, `emit.cpp`, lower.cpp placeholders, as one patch after Commit R.
