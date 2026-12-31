# il-analyst-D report 1: rule D with question 2266 is in the worktree and frozen as e1

`W` = the worktree, `S` = `W/build/s20/s2`, `D` = `S/il-analyst-D`.

## Outcome [R]
- `rule-d.patch` applied; 2266 added; `selftest_cases122.inc` intent-to-add. `format.sh --check`: 192 files conform.
- Build in `W`: rc 0. `cerastes-vir-selftest`: 6246 lowering cases, 2012 rejections, **0 problems** (`D/st.log`).
- Direct Silicon, the 20 `.vpr` that differ from `S/base/st` (`D/sil/*.out`, 2 at a time, `memrun`, 4 to 7 s each): 10 `verified`, 10 with exactly one error, each at the line of its `// expect:` header. No internal failure.
- Snapshot `refs/tmp/s20-s2-e1` = dc9bf78b95; `S/frozen/e1` ready (README, SHA256SUMS), checkout `S/e1-wt`. **Its `src/` is final; its `tests/` is whatever test-mutator had written at that minute** (do not take tests from it). `git status` inside `e1-wt` errors on the `third_party` symlinks (mkwt's layout).
- Frozen binary checked: `p/z_int_while.c` has 0 `li_` lines, `p/k_one.c` has 4.

## The choice: walk the VIR function body, not the lowered `out`
`lower.cpp`: `loop_element_index` (32625) returns null when `loop_starts_at_zero(s, i)` (32641); the new function is 32644 to about 32683. It finds the statement list that holds `s` and reads backward to the last Decl/Assign of `i`: a `Const` "0" behind `ReportAt`/`Convert` means no pair; any other writer of `i` (`scan_assigned`: nested ifs, loops, switches, `AssignE`) stops the search and the pair stays.
- Why VIR: the statement kinds are exact and `scan_assigned` already covers every writer of a local. The lowered list has temporaries, call targets and nested `low` blocks, and "the loop's own list" is not visible in it [I].
- One test per (loop, index), before `ghost_of`, the only place that makes a ghost: all leaves at one index go or stay together; no ghost, no `i0 <= i`, nothing for nested loops.

## Where the code reads more narrowly than the record's words (all keep or drop toward a false alarm)
- A `case` or a user label between the write and the loop: the pair **stays** (another way in). The record does not say this; one clause could be added to item 6.
- `i = 0; for (j = 0; i < n; ..)`: the loop's own list is the `for`'s block, so the pair stays (record: "own statement list").
- `const int z = 0; int i = z;`: the pair stays (not the literal).

## Cases (`selftest_cases122.inc`)
| case | shape | outcome |
|---|---|---|
| `loop_below_from_zero` (changed) | from 0; now also asserts no `li_` | one error, as before |
| `loop_below_inner_from_zero` | outer pair at `j` over `v[j].y`; inner `i = 0; while`, writes `v[i].x`, steps `j` | verified (`check(v[0].y == 2)`); text has `li_v_j__` and its line in the inner loop, no `li_v_i__` |
| `loop_below_inner_writes_below` | `inner_const_store_wrong.c` with 3 elements | one error at the `check` |
| `loop_below_zero_not_written` | `int z = 0; int i = z;` | verified; text has `li_v_i__` |

## Front-end forms (`D/p/*.c`, both modes, no Silicon, `D/probe.sh`)
- No `li_`: `for (int i = 0`, `for (i = 0`, `int i = 0; while`, `i = 0; while`, `size_t`, `unsigned char`, an `if` between, `i = 0, j = 0`, `int j = 0, i = 0`, `do`, two leaves, a nested `for (int j = 0`, an outer loop from 1 whose inner loop restarts at 0 (no pair in either).
- Pair kept: from 1; `int i = z`; `const int z`; `i = n - 1`; a `case`; a conditional `i = 1` between; `{ while }` in an enclosing block.
- A backward `goto` to a label before the loop is refused (`unsupported_statement`), so that shape cannot be written.
- Seen on the way, not this rule's: `CERASTES_INVARIANT`/`DECREASES` naming a variable declared in the `for`'s first clause is `error #20: identifier "i" is undefined`, both modes.

## Self-test texts
Only `e1e2b_loop_keep_false_alarm` (the approved flip) differs among the old files. Session 1 reported 20 old files with `li_` lines for rule D without 2266, so the other 19 (loops from 0) are the base's bytes again.

## Critic read [R code]
- **A right program ending in exit 3:** I find no new way. The change only removes one loop's own conjuncts. An outer pair that needs an inner loop's pair (inner stores `v[i].m` at the outer's `i`) cannot meet a dropped one: a drop needs a write `i = 0` in the inner loop's list, which lies inside the outer body, and then the outer has no pair either (`i` is not only stepped). Enclosing loops' `i0 <= i` come from `loop_below_` and are written before and apart from this test.
- **A loop that loses its pair and keeps a ghost or nested line:** none; `ghost_of` is not reached, so nothing enters `own` or `loop_below_`.
- Cost: one walk of the function body per leaf that would have a pair (the index walk already costs one walk of the loop per leaf).

## Not run
The lint (and `3l.patch`), `run_tests.py`, the time programs, the whole-tree regeneration and refusals, the lane. No counsel call. No process of mine is left.
