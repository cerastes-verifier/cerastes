# il-analyst-c report 1 (M4.7 s7, Part B2: VIR, check, lowering; and the audit B1 goto fix)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. Claims are [R] unless marked [I].

**Outcome: B2 is built in `$S/b-dev` and works with edg-backend-c's reader. The frame case (advisor finding 8) passes, the corpus Viper is unchanged, and I saw no wrong program verify. The audit's goto fix is done and patched out.** No decision is needed from you; two points to check are at the end.

## Patches
- `$S/part-b1-fix.patch`: `src/vir/vir.cpp`, `src/viper/selftest_cases95.inc`, against `refs/tmp/m4.7-s7-b1c`. It applies there, and `vir.cpp` and `selftest.cpp` syntax-check without B2. Its new cases ran only in the tree with B2 on top.
- `$S/part-b2-vir.patch`: 6 files (`vir.{h,cpp}`, `check.cpp`, `lower.cpp`, `selftest.cpp`, new `selftest_cases96.inc`), **on top of b1c plus the fix** (`git apply --check` passes on that base).

## Built
- `vir.cpp`: `loop_place_param` (2932), `requires_place_pair_atom` (2947), `requires_sites_loop_ok` admits the pair atoms, `predicate_loop_by_ref` (3774) takes the places. A cell is `{var, instance, param, atom}`; `framed_params` lists the places left in the frame. It also refuses an instance over `*b` that has no pair (a gap edg-backend-c found).
- `check.cpp`: the instance over `*n` only where the loop carries it; the pair's parameter copy is no holder; the written `owns(*n)` is the one invariant atom; `g(*n)` and `cerastes_old_value(g(*n))` after the loop's own instance over `*n`.
- `lower.cpp`: a framed place is no place of the loop (no row); a named one stays the automatic place and the written atom is NOTAUTO; the unit over the bare read; the written atom's rows between the framing row and the separation row, at entry and back edge, never after a leak row.

## A defect found and fixed in my own lowering
`cerastes_old_value(g(*n))` in an invariant read `*n` through the loop's guarded chain inside `old(..)`, which gives **null** for a place in the frame. With two places, only the framing row for `*b` then stopped the program (a false `permission` on a correct one). It now reads `old(.. pg(p_n.v) ..)` bare (`lower.cpp` 7486). Cases `ref_place_two_framed{,_ens}`.

## B1 lines changed by B2
- `vir.cpp`, the helper: the early return also looks at pairs; the two-cells phrase spells `*n`; the "beside the instance" phrase says `` `*n` `` for a place. The texts for locals are unchanged.
- `check.cpp`, `predicate_loop_rules`: the `by_ref` line moved to the top.
- `lower.cpp`: `loop_places` computes `by_ref` once (`left`); `loop_cell_rows` takes a `written` callback and reads the cell type through `by_ref_cell_type`.

## The audit's "Should fix" 1 and note 3
- **Narrower than the auditor's wording:** a declaration after the loop counts only in a block the `goto` leaves (one that does not hold the label). "Every declaration of the enclosing blocks" would refuse `ac5`, which must keep verifying.
- His probes, c23 and c++20: `u01`, `y04`, `ac6`, `y08`, `y05` get item 23's refusal at the C line; `ac1`, `ac5` verify.
- Cases: `refrej_two_instances_one_cell`, `refrej_list_instance`, `refrej_goto_out_late_cell`, and the accepting `ref_local_goto_beside_late_cell` (the `ac5` shape; lint-owner: one new emitted file).

## Proof
- **Frame case** (`$S/il-analyst-c/frame/`): the program of `pred_place_reject_predicate_loop.c` verifies; `1 == 2` at the body's start, its end, after the loop and at the function's end is each the reported error; without `*n = NULL;` it fails `postcondition`. Both modes.
- **`break` and an inner ordinary loop**, `*n` framed and carried (`probes/`, C23): the right ones verify, the `1 == 2` twins fail.
- **Self-test:** 5240 lowering cases, 1622 rejections, 0 problems. B1's 10434 files are byte-identical; the only new files are `ref_place_*` and the one goto case.
- **Silicon:** every `ref_*` case, `$S/il-analyst-c/prove5.log` (runner `prove.py`: `run_tests.py`'s header parser and comparison over direct Silicon; I ran no `run_tests.py`). Result: 40 of 40 PASS on the final emission (22 `ref_place_*`, 18 `ref_local_*`).
- **Corpus:** edg-backend-c's regeneration with the combined binary (before the goto fix and formatting): 31070 files, only `.regen.lock` and `MANIFEST` differ from `$S/base/vpr` (`cmpvpr.py`, run by me too). The goto fix changes only which loops are refused, and was **not** followed by a new regeneration.
- **Emitted C program** (`emit/fill.vpr`): the rows follow item 23's order; against S63 the one addition is the framing row.

## For others
- **lint-owner:** `$S/part-b-rows.md` now has B2's rows and three failing classes (84 problems in 23 files with the lint as it stood; B2's guarded chain has two arms).
- **edg-backend-c:** his `rejections` step failed (`bin` has no `cerastes-fe.sh`), so the rejection list is not compared. His draft `pred_place_loop_two_places_other_count.c` also reports `overflow` at L68 (an unbounded count in its `ensures`), beside the predicted `postcondition`.

## Points to check
1. A framed `*n` refuses every outward `goto`, also one that leaves no scope (the record's wording; fail closed).
2. The stray `.vpr` in the worktree root was not from my runs as far as my commands show: each `--keep-vpr` of mine names a path under `il-analyst-c/`.

## Housekeeping
One Silicon pass was cut by a 165 s `timeout` wrapper around `xargs`; three JVMs of its last batch ran on as orphans in their own scopes, finished, and are gone. No process of mine is left. I am at about 500k tokens: use a fresh agent for more work (state: `$S/il-analyst-c-state.md`).
