# The spikes of S12's planning (2026-12-23)

Run from the planning session with the owner's word (question 1100), one verifier run at a time, on a loaded
workstation (M4.7 session 5 and M5b were live; load average 11 to 24). **The binary and the base text:** the M5b
worktree's build of 2026-12-23 09:15 (`.claude/worktrees/m5b/build/cerastes`, with its `build/env.sh`) and its
regeneration `build/m5b/s1b/diff/base-vpr` (13,086 programs); that branch's `src/vir`, `src/viper` and
`scripts/lint_viper.py` are `main`'s (`git diff main m5b -- src` shows `src/backend/encode.cpp` only, question
747's fix). Both may be gone: any build of `849b4b64` gives the same Viper for these programs. Silicon as the
driver runs it (`tools/sil.sh`: `-Xss128m`, `--numberOfErrorsToReport 0`, `--numberOfParallelVerifiers 1`,
`--exhaleMode=2` when the file declares a predicate). The files are in this directory; a log's paths name the
session scratchpad they were made in.

**The hand edit** (`tools/move_ret.py <in.vpr> <out.vpr>`, reading `<in.vpr>.map`): for every `goto l_end` inside
a `while`, the rows between the result's assignment (`res… :=`; for a `void` return, the first row of the
`return`'s C line) and the `goto` move, re-indented, after a new `label l_ret__<k>` set before `label l_end`,
each landing ending in `goto l_end`, with one `goto l_end` before the first landing; the jump in the loop becomes
`goto l_ret__<k>`. `<out.vpr>.origin` gives each new line's base line, through which `tools/judge.py` maps
Silicon's errors back to categories and C lines by the base map.

## Spike 1: the three pins (`spike1/<name>.base.vpr`, `.new.vpr`, their `.log`)

| Program (C23) | Base | Moved |
|---|---|---|
| `own_list_limit_ordinary_loop_return` (an ordinary loop, a list holder's site in the frame, a fold on demand in the rows) | the token row of `s` fails (`permission` L29), 7.0 s | verified, 6.2 s |
| `own_list_limit_loop_return_frame` (a predicate loop; exhale mode 2) | the token row of `s` fails (`permission` L30), 6.7 s | verified, 5.7 s |
| `loop_reassigned_param_return_no_atom` (a parameter the function assigns) | `perm(p.v_int) == write` fails (`permission` L18), 2.8 s | verified, 3.0 s |

## Spike 2: every program with a `return` inside a loop (`spike2/list.txt`, `sweep.txt`; the 113 moved texts and their logs, 8 MB, are not kept: `tools/sweep.sh` makes them again from a base regeneration)

113 of the 13,086 base programs have a `goto l_end` inside a `while` (57 sources: 53 in `tests/memory`, 2 in
`tests/scalar`, `doc/modules/ROOT/examples/memory/leave_block.c` and `pointer_arithmetic_contract.c`; 105 at loop
depth 1, 8 at depth 2; one such `return` per method). Each was moved and run (`tools/sweep.sh`, then
`tools/judge.py`): **107 report exactly their `expect:` lines** (category and C line; 52 verified, 55 with their
errors, among them the true errors whose rows moved: `array_loop_return_keep`, `forall_search_wrong`,
`jump_return_loop_cell_consumed`, `loop_cell_declared_after_post`, `loop_return_owns_consumed`,
`loop_return_param_cell_consumed`, `owning_field_loop_return_leak`, `owning_field_loop_return_nested_leak`,
`range_loop_search_post`); **6 differ: the three pins in both modes, now verified.** Times of the moved text
under load: 486 s in all, median 3.6 s, the largest 13.0 s. Four of the slowest again, back to back (base, moved):
`forall_sorted_loop_reversed` 5.4, 5.4; `owning_field_loop_local` 4.8, 5.4; `forall_search_wrong` 4.7, 3.9;
`owning_field_loop_local_written` 4.2, 4.3 (`basetimes.txt` holds the first, uneven pass).

## Spike 3: new shapes (`spike3/<name>.c`, its moved text `<name>.new.vpr`, `results.txt`; the base text is what `cerastes verify --keep-vpr` gives)

Each function has `requires(cerastes_owns_block(q) …)` and the same site in its `ensures`, and a loop that does
not name `q`. The vacuity twin (`<name>.vac.vpr` in `results.txt`) is the moved text with `assert false` first in every landing.

| Program | Base | Moved | Vacuity twin |
|---|---|---|---|
| `p1_block_param` | `permission` at the `return` | verified | reported |
| `p2_struct_block` (a structure; `s->x == 7` in both clauses) | `permission` | verified | reported |
| `p4_nested` (the `return` at loop depth 2) | `permission` | verified | reported |
| `p5_for_switch` (`for`, a `switch` with two returns) | `permission` at both | verified | both reported |
| `p6_void` (`return;`) | `permission` | verified | reported |
| `p7_three_returns` (two in one loop, one in a second) | `permission` at all three | verified | all three reported |
| `p8_heap_local` (a `malloc`ed local written in the loop, freed at the `return`) | `permission` | verified | reported |
| `p9_struct_result` (a structure returned by value) | `permission` | verified | reported |
| `m1_mix_alias` (`reads(*p)`, `reads(*q)` used by the loop, beside the block site) | `permission` | verified | reported |
| `a1_aggregate_array` (an array of structures in scope) | `permission` | verified | reported |

| Wrong program | Base | Moved |
|---|---|---|
| `w1_freed_before` (`free(q)` before the loop) | `permission` L13 (the `return` in the loop), `permission` and `uninitialized` L18 | the same three |
| `w2_leak` (a heap local not freed at the `return` in the loop) | `permission` L16: the false alarm hides the leak | `leak` L22 (the closing brace) |
| `w3_post` (`return 3` against `r <= 2`) | `permission` L12 | `postcondition` L12 |
| `w4_value_changed` (`s->x = 8` before the loop, `s->x == 7` promised) | `permission` L14 | `postcondition` L14 |

**An outward `goto`** (`g1_goto_out_scope`: the `goto` leaves a block that encloses its loop and holds a cell):
verified on the base; no landing, no change.

**A literal** (`l1_literal`: a pointer local into `"abc"` read in the loop, beside the block parameter): exit 3
on the base, "an automatic permission invariant of this loop … might not hold on entry"; `l5` (the same with
`break`, no `return` in the loop) alike; `l2`, `l3`, `l4` (no block parameter; `main`) and `l7` (no loop)
verify. It is the item `internal/notes/m4.8.md` 364 lists, older than S12 and not its subject; S12's literal test
uses a shape that verifies without the `return` first.

## What was read, not run

Silicon's `Executor.scala` 96 to 104 (`handleOutEdge`: on an out-edge the state's heap is merged with the head of
`invariantContexts`, which is popped) and 258 to 305 (the loop head pushes the leftover state); silver's
`LoopDetector.scala` 296 to 345 (an edge that leaves `out` loops becomes `out` out-edges through intermediate
blocks). `lower.cpp` 10923 to 10925 (the return's fold on demand does not read `loop_stack_`), 28207 to 28252 and
30480 (`loop_stack_`), 22743 to 22815 (`ret()`), 34455 to 34481 (the epilogue).
