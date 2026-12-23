# test-mutator report 3 (S11 session 1): the re-based twin, and Part A's proofs

## Item 1: the about-zero twin re-based (done)
In `W` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11`, `tests/memory/`:
- `negative/heap_array_loop_cell_invariant_about_zero.c` replaced (`invariant-entry @ L20`): a cell from a declared function, no token held.
- new positive partner `heap_array_loop_cell_callee_read.c` (differs only in the invariant; `callee.c` differs in more).
- Frozen base, both modes: both `permission` at the clause, as pre-registered (`before-zero2.log`); native-ok passes.
- **Detection shown on this file** [R] (`S/test-mutator/zero-mut/`): on the Viper `a1` emits (c23), Silicon reports the one error;
  with `!tk` -> `tk` in the two value arms it verifies. The header says exactly that.
- `prereg.md` says it is a replacement of an uncommitted file.

## Item 2: the proofs
**All 37 files give their `expect:` outcome in both modes on `frozen/a1`: 74 of 74 verify runs, 0 FAIL lines** [R]
(`S/test-mutator/proofs/a1.log`, `a1.times`; 23:35 to 23:45 UTC, one file at a time at `--jobs 1`, here). Harness totals over the
invocations: 202 passed, 0 failed, 0 skipped (verify, native-ok and canaries). Times are per file, both modes, including compile
checks and canaries (total 583 s); none is near a limit.

- Every class positive and every twin that failed with `permission` on the base now gives its own row; the two that passed on the base
  (`freed_before`, `interior_wrong`) still do, and so do the handoff twin and T-C's four files (predicted unchanged).
- F1: `heap_array_loop_struct_member_ptr_unit.c` verifies in both modes, its two twins report `check @ L38`.
- F1 flip is done in the working tree (`mv`/`rm`, no git command): positive in `tests/memory/`, its two twins in `negative/`, the old
  pin removed. `--check-headers`: 10973 of 10973 ok.
- `a1`'s binary and source checksums verified before the run; `src/` still matches `SRC.SHA256SUMS` after it.

- One stale comment, unchanged: `tests/memory/heap_array_loop_struct_member_ptr.c`'s `Pins:` still calls the `_unit` file "the pin".

## Deviation
My item-1 "before" run (23:28:21 to 23:28:44) overlapped the il-analyst's run: I had checked for a runner at 23:27:02 and did not
check again before it. No files were shared (theirs runs `.vpr` cases, which take no `build/vpr` lock), but it was two runners at once.

## The table

| file (under `tests/memory/`) | expect | c23 | c++20 | s |
|---|---|---|---|---|
| `heap_array_loop_cell_array_and_member.c` | verified; native-ok | PASS | PASS | 20 |
| `heap_array_loop_cell_array_member.c` | verified; native-ok | PASS | PASS | 14 |
| `heap_array_loop_cell_callee.c` | verified; native-ok | PASS | PASS | 12 |
| `heap_array_loop_cell_callee_read.c` | verified; native-ok | PASS | PASS | 17 |
| `heap_array_loop_cell_either.c` | verified; native-ok | PASS | PASS | 24 |
| `heap_array_loop_cell_interior.c` | verified; native-ok | PASS | PASS | 18 |
| `heap_array_loop_cell_invariant_read.c` | verified; native-ok | PASS | PASS | 20 |
| `heap_array_loop_cell_member_param.c` | verified; native-ok | PASS | PASS | 16 |
| `heap_array_loop_cell_nested_member.c` | verified; native-ok | PASS | PASS | 18 |
| `heap_array_loop_cell_unwritten.c` | verified; native-ok | PASS | PASS | 18 |
| `heap_array_loop_cell_written_site.c` | verified; native-ok | PASS | PASS | 20 |
| `heap_array_loop_owner_handoff_read.c` | verified; native-ok | PASS | PASS | 20 |
| `heap_array_loop_range_maybe_null.c` | verified; native-ok | PASS | PASS | 22 |
| `heap_array_loop_struct_member_ptr_unit.c` | verified; native-ok | PASS | PASS | 16 |
| `heap_array_share_given_no_loop.c` | verified; native-ok | PASS | PASS | 12 |
| `heap_char_loop_cell_member.c` | verified; native-ok | PASS | PASS | 15 |
| `negative/heap_array_loop_cell_array_and_member_past_end.c` | error out-of-bounds @ L34 | PASS | PASS | 24 |
| `negative/heap_array_loop_cell_array_and_member_wrong.c` | error check @ L37 | PASS | PASS | 23 |
| `negative/heap_array_loop_cell_array_member_wrong.c` | error check @ L31 | PASS | PASS | 14 |
| `negative/heap_array_loop_cell_callee_twice.c` | error permission @ L30 | PASS | PASS | 13 |
| `negative/heap_array_loop_cell_callee_wrong.c` | error check @ L28 | PASS | PASS | 13 |
| `negative/heap_array_loop_cell_either_old.c` | error check @ L39 | PASS | PASS | 17 |
| `negative/heap_array_loop_cell_freed_before.c` | error permission @ L30 | PASS | PASS | 12 |
| `negative/heap_array_loop_cell_interior_wrong.c` | error check @ L29 | PASS | PASS | 12 |
| `negative/heap_array_loop_cell_invariant_about_zero.c` | error invariant-entry @ L20 | PASS | PASS | 11 |
| `negative/heap_array_loop_cell_invariant_read_wrong.c` | error check @ L31 | PASS | PASS | 15 |
| `negative/heap_array_loop_cell_member_param_vacuity.c` | error check @ L26 | PASS | PASS | 14 |
| `negative/heap_array_loop_cell_nested_member_wrong.c` | error check @ L32 | PASS | PASS | 15 |
| `negative/heap_array_loop_cell_never_freed.c` | error leak @ L34 | PASS | PASS | 12 |
| `negative/heap_array_loop_cell_unwritten_wrong.c` | error check @ L33 | PASS | PASS | 13 |
| `negative/heap_array_loop_cell_written_site_wrong.c` | error check @ L34 | PASS | PASS | 16 |
| `negative/heap_array_loop_owner_handoff_read_uninit.c` | error uninitialized @ L23 | PASS | PASS | 16 |
| `negative/heap_array_loop_range_maybe_null_wrong.c` | error check @ L27 | PASS | PASS | 16 |
| `negative/heap_array_loop_share_given_false_alarm.c` | error permission @ L24 | PASS | PASS | 11 |
| `negative/heap_array_loop_struct_member_ptr_unit_false_check.c` | error check @ L38 | PASS | PASS | 11 |
| `negative/heap_array_loop_struct_member_ptr_unit_old_value.c` | error check @ L38 | PASS | PASS | 12 |
| `negative/heap_char_loop_cell_member_wrong.c` | error check @ L30 | PASS | PASS | 11 |
