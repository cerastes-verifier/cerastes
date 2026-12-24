# il-analyst report 2: Part F in the VIR and the lowering (15:51Z, 2026-12-24)

**Outcome: Part F stands in `W`. The proof holds: the changed programs are exactly T-F's 98 in each mode, `unnest.py` accepts every one, everything with d = 1 is byte for byte the base, maps too. No stop.** [R]
No existing expectation changed outside the eight approved Part F flips. No `inhale`, no axiom, no change to an existing row's condition.

## Files changed [R] (`git -C W diff --stat`; `format.sh --check`: 159 files conform)
- `src/vir/vir.cpp`, `vir.h`: `open_nodes(f)` (openers (i) to (iv); a `do ... while (0)` is no loop; the free rule covers the loop's body and step).
- `src/vir/lower.cpp`: `fold_depth`, `FoldHandOver`, `fold_node` (recursive), `fold_on_demand`; `link_cell` gives the flag cell; (C2) node and payload rows; texts; the return note on nested separation rows (edg-backend's finding, fixed).
- `src/viper/selftest_cases100.inc` (new; `git add -N` done), `selftest.cpp` (include, `define_s13f_cases`, two Kit checks `forbid_map`, `require_note`).
- `scripts/check.sh`: `VIR_CASES_MIN` 5200 -> 5222. `VIR_REJECTIONS_MIN` unchanged (no new rejection case).

## Proof [R]
- `regen_vpr.py`, final binaries: 15534 files expected and written, 0 missing (`il-analyst/w-vpr`, `w-regen.log`).
- `tools/unnest.py base/vpr il-analyst/w-vpr`: rc 0, `only in base: 0`, `only in new: 0`, `NOT item 17: 0` (`il-analyst/unnest.log`). Two `NOTE:` lines (a mutual pair with no root fold in the file: its limit).
- Its 196 changed (program, mode) pairs equal T-F's list exactly (`comm -3` of `changed.txt` and `tf-both.txt` is empty).
- VIR self-test: 5222 lowering cases, 1597 rejections, 0 problems. Against `base/st`: 22 new cases, 10 older cases' Viper changed (d >= 2), each text check and map expectation unchanged, each passes in Silicon:
  `listpb_written_fold_of_a_folded_node`, `listpb_written_fold_without_the_next_list`, `listpb_written_forms`, `listpb_written_unfold_twice`, `listpc_walk_keeps_the_list`, `listpc_walk_with_two_nodes_open`, `partb_dispose_on_a_fresh_node_fails`, `partb_tree_insert`, `partl14_node_site_loop`, `partl14_node_site_loop_without_detach_fails`.
  **No pinned text of cases 58/59/60 changed** (the "one node back" cases have d = 1).
- The current lint (lint-owner's working copy) is clean over the 196 changed Viper files and the new and changed self-test cases. It refused the first clause order of two of my self-test programs (block site before the list instance); the encoder's order is instance, site, unit over the site's leaf; I reordered.

## Silicon (this workstation, memrun, 1 or 2 at a time, C23) [R]
- The eight Part F flips: all `verified`.
- The 11 added must-fail programs of T-F: each at its category and line (`rec_assign_param`: `termination` L31). The 4 added positives (`two_children` d=3 among them): `verified`.
- `own_tree_bst`, `own_tree_fold_written_deep`, `own_tree_join`, `own_tree_callarg_assign_local`: `verified`.
- Planning's programs: `rotate`, `swap`, `third`, `two_new`, `rotate2` verified; `levels_shared` held row (`permission`); `site_deep` (C2) row; `two_new_lost`, `rotate_wrong` `leak`; `swap_cycle` held row at the last level. One error each.
- Time, pairs run one after the other (load about 55, not "alone"): `own_tree_bst` 21.7 -> 25.3 s (1.17), `fold_written_deep` 42.6 -> 42.1 s. Section 4's rule is NOT otherwise measured.
- **Not run by me:** all 98 changed programs in both modes and both binaries (the plan's budget row "the old computer"). Say who does it; `il-analyst/changed.txt` is the list.

## The advisor's watch item: `ptr_use` after the folds [R] (`il-analyst/probes/`, final binaries)
| probe | base | now |
|---|---|---|
| `ptr_use_open.c` (`peek(s, m)`, `m` the open second node, plain pointer) | `:17: error: permission: calls `peek` without holding the list `s->head->next` owns: cerastes folds one node back, write `CERASTES_FOLD` for the nodes beyond` | `:17: error: lifetime: uses `m` after the object it points to may have ended` |
| `ptr_use_written.c` (the same with a written `CERASTES_FOLD` of `m` first) | `:18: error: lifetime: uses `m` after the object it points to may have ended` | the same line |
| `ptr_use_return.c` (`return m;`, a plain pointer result, the list in `ensures`) | `:12: error: permission: `second` returns without holding the list `s->head->next` owns: ...` | **verified** |
- Where the row stands: `assert (v_m != null) ==> (perm(lvloc(block_of(v_m)).lv) > none)` comes after every fold and after the instances' held and liveness rows, right before the method call. The nested fold has consumed `m`'s liveness cell, so the row fails: a mapped row, fail closed, and what a written fold gives today. A correct C program stays refused, now with another category. No row at a return reads the returned pointer's liveness, so `return m` verifies (right: the value is valid, and the caller gets no permission for it).
- Nothing changed for it.

## Texts (new) [R]
- `calls `f` with the list `x->next` owns, but it may share a block with a block site of its `requires`` (noun as the predicate's: list, tree, nodes)
- `promises the list `x->next` owns on return, but it may share a block with a block site of the `ensures`` (+ note "this is the postcondition")
- `calls `f` with the allocation `x->next->rec` points to, but it may share a block with a block site of its `requires``
- `promises the allocation `x->next->rec` points to on return, but it may share a block with a block site of the `ensures`` (+ note)
- held rows: `... without holding the list `x->next` owns` (upper levels), `...: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond` (last level).
- block rows of a call and a loop: `cerastes folds the open nodes back on demand`.

## For the record and the pages (the orchestrator) [R]
1. **"folding it back needs" never reaches a user.** `folding one node back needs` is in no map of the whole baseline (`grep` of `base/vpr`: 0 files): at a call `loop_why` replaces that wording. Implemented as written; the record's "Texts" sentence names a text no one sees. No action needed unless a page quotes it.
2. **A literal `NULL` hand-over is d = 1 whole** (no block, today's words), also in a function with d > 1.
3. Loops hand in no sites. The record's "a loop's invariant has none beside an instance" holds in code: `check.cpp` refuses any atom, a block atom included, in the invariant of a predicate loop (`predicate_loop_rules`, the `has_atom` rows).

## Processes and scratch
No process of mine is running. Removed: the side worktree `il-analyst/wt` and the scratch Viper of T-F. Kept: `il-analyst/w-vpr` (the proof's tree), `w-bin`, logs, `part-f-rows.md`.
