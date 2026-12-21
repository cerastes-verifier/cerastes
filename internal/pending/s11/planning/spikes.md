# The spikes of S11's planning (2026-12-21)

Run from the planning session with the owner's word (question 750), one verifier run at a time, on a loaded
workstation (M4.6 session 10 and M4.7 session 1 were live; load average 10 to 17). The binary: M4.6 session 10's
frozen base at `6e27aaf7` (`.claude/worktrees/m4.6/build/m4.6/s10/frozen/base/cerastes`, with that session's
`base-wt/build/env.sh`; both may be gone: any build of `6e27aaf7` gives the same). C23 only. Silicon directly:
`$CERASTES_JAVA -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1
<file>`. The files are in this directory; a log's paths name the session scratchpad they were made in.

## Spike 1: which shapes lose their loop place (`spike1/<name>.c`, `spike1/out/<name>.log` and `.vpr`)

Each program is a function with a loop that writes through a pointer local; `<name>_unit.c` is the same file plus
an unrelated function that allocates an array of the pointee type (`malloc(n * sizeof(int))`, or `malloc(n)` for
`char`).

| Program | Alone | With the unrelated array |
|---|---|---|
| `s01_member_local` (`r = &s->b`, `s` a heap structure the loop does not name: the pin) | verified | `permission` L21 |
| `s08_member_param` (`x = &s->b`, `s` a parameter with `cerastes_owns_block`: `tests/memory/heap_loop_member_param.c`) | verified | `permission` L13 |
| `s14_two_level` (`r = &s->in.b`) | verified | `permission` L22 |
| `s16_array_member` (`r = &s->a[1]`) | verified | `permission` L20 |
| `s06_char_member` (`char *r = &s->c`; the other function allocates a `char` buffer) | verified | `permission` L21 |
| `s02_callee_result` (`r = get()`, `ensures(r, cerastes_owns(*r))`) | `permission` L17: no heap call in the unit (record 0064 item 15's listed false alarm); `s02_callee_result_heapunit` (an unrelated `malloc(sizeof(int))`): verified | `permission` L17 |
| `s03_field_load`, `s04_param_copy`, `s10_ptr_ptr`, `s13_global` (covered by another place) | verified | verified |
| `s05_local_struct` | `postcondition` in both (the probe's own invariant is too weak; no `permission`) | the same |
| `s18_array_and_member` (a heap array `p[i]` and `r = &s->b` in one loop) | — | `permission` L26 |
| `s19_either` (`r` is `p` or `&s->b` by a parameter) | — | `permission` L29 |

## Spike 2: the cell place added by hand (`tools/add_cell_place.py`; `spike2/<name>.new.vpr`, `.new.log`)

The script adds, for each variable with a whole-block place, the one-cell place of a unit without the array (its
snapshots, four invariants, back-edge rows) under `(B != null) && (!tk_<tag>)`: conjuncts 1 and 2 of the plan's
item 19a only (no apart conjuncts, no case splits, no read-chain arms). All seven verify:
`s01_member_local_unit` 11.0 s, `s02_callee_result_unit` 8.1 s, `s08_member_param_unit` 10.5 s,
`s14_two_level_unit` 9.8 s, `s16_array_member_unit` 9.7 s, `s18_array_and_member` 10.2 s (both variables' places),
`s19_either` 7.5 s. Vacuity twins (`assert false` after the loop; `<name>.vac.vpr`, `.vac.log`) of `s01`, `s18`
and `s19`: each reports "Assertion false might not hold".

## Spike 3: the cost (`spike3/<name>.base.vpr`, `.new.vpr`, their `.log` and `.time`)

Base Viper from M4.6 session 10's regeneration, edited by the same script; one run a side (wall seconds, base then
new): `heap_array_walk_pointer` 15.9, 14.8; `heap_array_fill_read` 20.6, 19.3; `heap_array_fill_sum` 15.9, 14.2;
`heap_array_borrow` 11.0, 9.2; `merge_sort_array` 295.9, 178.6 (`merge.results`; user time 340 s and 222 s; the
repeats and the `_wrong` twin were stopped; the test's own note has 70 to 86 s on a quiet machine).
`heap_char_walk_pointer` was not edited (the script has no range for `schar`).

## Spike 4: the residuals (`spike4/<name>.c`, `spike4/out/`)

| Program | Base | With the null test set by hand (`out/<name>.new.vpr`) |
|---|---|---|
| `r1_param_beside_null_param` (two parameters with block atoms, the first `a == NULL \|\| …`; the loop calls a callee that takes and returns `cerastes_owns_block(b)`) | `permission` L15 | verified 6.4 s; vacuity twin reported |
| `r2_local_beside_null_param` (a local block beside a parameter that may be null) | `permission` L20 | verified 7.0 s; vacuity twin reported |
| `r2b_local_beside_null_local` (a local block beside a local that is null) | `permission` L20 | verified 5.7 s; vacuity twin reported |
| `r1_control_nonnull`, `r2_control_nonnull` (the other root never null) | verified | — |
| residual 3: `r3_range_plain`, `r3_range_maybe_null`, `r3_range_maybe_null_unused`, `r3b_empty_range_separate`, `r3c_empty_range_used`, `r3d_reads_range`, `r3e_guarded_m`, `r3f_null_or_range_used` | all verified | — |

The hand edit: every `(block_of(X) != block_of(O))` of the file becomes `((O != null) ==> (block_of(X) !=
block_of(O)))` (four lines each: the token invariant, its value line, its back-edge row, the leak row's term).

## Counts from M4.6 session 10's base regeneration (12,696 files)

- `va-list.txt`: the 38 programs whose Viper assigns a `tk_h<k>` ghost (31 tests, 4 long tests, 3 doc examples);
  30 self-test cases have one.
- `vb-prediction-rough.txt`: 134 programs with any block disjointness in a file that has a token place (a loose
  upper bound for Part B's set; the session cuts the list by its rule).
- 1,951 programs declare `field tok`; 681 of them have a `while`.
