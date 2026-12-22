# S11 Part U: the unit-switch sweep (Commit 1, `cb9497fd`; on the box, 2026-12-22)

**Claim tested** (record 0065 item 19 "Amended by S11"; question 755): giving a heap unit an unrelated counted allocation changes no
outcome of a function with a loop, except through item 17's rows outside the loop's places and clauses.

**Result.** **No verdict changes: every positive still verifies, every must-fail program still fails; none of them verifies.** **The
claim does not hold for the set of reported errors**: 15 must-fail programs report a different set (14 lose one to three errors, 1
gains one). 14 of the 15 give the same errors on the pre-S11 base (`6e27aaf7`) with the function appended, so they predate Part A;
the fifteenth is closer to its `expect:` lines with Part A than on the base.

## Counts

| | |
|---|---|
| selected (base Viper declares `field tok` and has a `while`) | 681 |
| not in Commit 1's tree (the file F1 moved: `negative/heap_array_loop_struct_member_ptr_unit.c`; its new form has its own `int` array) | 1 |
| refused the appended lines | 0 |
| run | 680 (276 positives, 404 must-fail); 1339 (file, mode) verify runs, 11 of the programs long |
| harness totals | 2426 passed, 29 failed, 0 skipped; native-ok clang 556, GCC 556 |
| unchanged | 665 programs |
| differing | 15 programs (29 (file, mode) lines; the vlibc one is c23 only) |
| must-fail that verified / positive that failed / timeout or internal error / `oom_kill` | 0 / 0 / 0 / 0 |

Not swept: the tests Commit 1 and Commit 2 add (they are not in the base regeneration, and Part A's have their own arrays).

## The differences

"where" (corrected 2026-12-22 on the advisor's reading): **L** = at a row of the loop's body or back edge, 14 programs (by the plan: a
finding for Part A, the owners' rows included); **A** = after the loop, 1 program (`renewed_consumed`, and one of the errors of the long
test). **The eight `lifetime` rows are one shape:** inside the loop, on the line that reads the owner right after `free(X->data)` failed
its rows; the appended function makes `int` array-allocated, so that `free` has item 17's per-type rows. Shown for one of the eight
(`..._replace_name_...`: without its lines 30 to 32, the `free`, the `lifetime` row is not reported without the function either); the
other seven by their shape. Every
program without the function gives exactly its `expect:` errors on Commit 1 (run beside it). Every difference is the same in c23 and
c++20.

| program (`tests/memory/negative/` unless said) | modes | errors: expected -> with the function | the rows that differ (source line, driver's message) | where | on the pre-S11 base with the function | what the program is |
|---|---|---|---|---|---|---|
| `long/ owning_field_loop_chain_cell_write_false_alarm.c` | c++20 c23 | 10 -> 7 | lost L55 permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocati...<br>lost L55 permission: the loop needs owning field `a.b` to point to a block the function holds, or to be null<br>lost L57 invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global ... | L + A | the same | pinned false alarm |
| `heap_loop_replace_false_alarm.c` | c++20 c23 | 9 -> 7 | lost L39 permission: an iteration of this loop ends with `*p` holding something other than what it began with<br>lost L39 permission: an iteration of this loop ends with `*q` holding something other than what it began with | L | further from `expect:` (5 errors: also lacks `ends without the permission to *p`/`*q`) | pinned false alarm |
| `vlibc/ vlibc_alloc_loop_replace_false_alarm.c` | c23 | 9 -> 8 | lost L40 permission: an iteration of this loop ends with `*q` holding something other than what it began with | L | the same | pinned false alarm |
| `marked_pointee_global_loop_marked.c` | c++20 c23 | 6 -> 4 | lost L28 permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocati...<br>lost L28 permission: the loop needs owning global `gp` to point to a block the function holds, or to be null | L | the same | conservative rows on a correct C program (Pins: "the sound direction") |
| `owning_field_loop_chain_null_owner_false_alarm.c` | c++20 c23 | 4 -> 3 | lost L36 invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global ... | L | the same | pinned false alarm |
| `ptr_step_global_alias_loop_wrong.c` | c++20 c23 | 1 -> 2 | **new** L36 permission: reads `*start` without owning it: the object it points to may have ended, or `start` ma... | L | the same | must-fail; its own row (L42) still reported |
| `owning_field_loop_owner_renewed_consumed.c` | c++20 c23 | 9 -> 8 | lost L43 invalid-free: frees `v`, which may already be freed or may not be an allocation (a local, a global or... | A | the same | must-fail (the `renew` call rows still reported) |
| `owning_field_loop_owner_replaced_alias_false_alarm.c` | c++20 c23 | 5 -> 4 | lost L32 lifetime: uses `v` after the object it points to may have ended | L | the same | pinned false alarm |
| `owning_field_loop_owner_replaced_in_expr_no_invariant.c` | c++20 c23 | 5 -> 4 | lost L37 lifetime: uses `v` after the object it points to may have ended | L | the same | needs a written invariant (Pins) |
| `owning_field_loop_owner_replaced_no_invariant.c` | c++20 c23 | 5 -> 4 | lost L32 lifetime: uses `v` after the object it points to may have ended | L | the same | needs a written invariant (Pins) |
| `owning_global_call_dangling_closure.c` | c++20 c23 | 8 -> 7 | lost L42 lifetime: uses `gp` after the object it points to may have ended | L | the same | must-fail (the call's rows still reported) |
| `owning_global_loop_replace_call_type_false_alarm.c` | c++20 c23 | 7 -> 6 | lost L39 lifetime: uses `gp` after the object it points to may have ended | L | the same | pinned false alarm |
| `owning_global_loop_replace_expr_false_alarm.c` | c++20 c23 | 5 -> 4 | lost L39 lifetime: uses `gp` after the object it points to may have ended | L | the same | pinned false alarm |
| `owning_global_loop_replace_name_false_alarm.c` | c++20 c23 | 5 -> 4 | lost L33 lifetime: uses `gp` after the object it points to may have ended | L | the same | pinned false alarm |
| `owning_global_loop_replace_ptrptr_false_alarm.c` | c++20 c23 | 5 -> 4 | lost L34 lifetime: uses `gp` after the object it points to may have ended | L | the same | pinned false alarm |

## What is and is not established

- **[R] No user-facing check row is dropped.** Position maps of all 1339 (file, mode) pairs, Commit 1's lowering without and with the
  function, own lines only: the only mapped rows that stop being emitted are the internal `the lengths of a block` rows (1275), where
  the array forms replace the one-object ones. No `permission`, `lifetime`, `invalid-free`, `leak` or other user-facing row is lost or
  emitted fewer times. New rows appear (518 maps): the `... takes X as one object, but it may be an array` family (item 19's
  `len == 1` rows).
- **[I] Why errors disappear:** the rows are still emitted and Silicon no longer reports them. They are, by inference, follow-on reports: after a
  failed row Silicon assumes it and goes on, and what follows from that differs once the block lengths are no longer pinned to 1. Not
  reduced row by row. In each must-fail program that has a real defect (`renew_consumed`, `call_dangling_closure`,
  `ptr_step_..._wrong`) the errors at the defect are still reported.
- **The one new error** (`ptr_step_global_alias_loop_wrong`, `a[i] = *start`): a false alarm on a read that is valid, fail closed.
  [I] the block of `start` is carried by the owning global `g`, which holds the interior pointer at the loop's entry, so `start`'s own
  places are off and no carrier holds that slot (the last sentences of record 0065 item 19a). Same on the base. Not reduced to a
  smaller program.

## Deviations from the plan's text

- The appended function **returns early after each failed `malloc`**. Without that each of its 11 unchecked allocations doubles
  Silicon's paths: the function alone did not verify in 200 s (guarded: 17 s).
- The `native-ok` lines stay (settled before).

## Exact commands

Local (`W` = the S11 worktree, `S` = `W/build/s11/s1`, `U` = `S/test-mutator-b/u`; frozen `a1` = Part A, the same driver and front end
as Commit 1):

```
git archive cb9497fd tests doc include | tar -x -C S/test-mutator-b/u-scratch/root
python3 -I S/tools/unit_switch.py select --vpr S/base/vpr --out U/selected.txt          # 681; U/files.txt = less the moved file
python3 -I S/tools/unit_switch.py apply --root S/test-mutator-b/u-scratch/root --vpr S/base/vpr --manifest U/manifest.tsv --harness W --files $(cat U/files.txt)
python3 -I S/tools/unit_switch.py check --root S/test-mutator-b/u-scratch/root --vpr S/base/vpr --manifest U/manifest.tsv --cerastes S/frozen/a1/cerastes --work U/vpr-new --harness W -j 6    # no Silicon: 680 checked, 0 problems, 0 skipped
```

Box (`clang4.cpp.al`; `~/cerastes-s11/unit-switch` = a copy of the lane `base` at Commit 1 with its build; container `s11-unit`,
`--init --memory 130g --cpus 32`, later 64; the 680 changed files copied in by tar, sha256 checked):

```
python3 scripts/run_tests.py --long -j 24 $(cat build/s11u/files.txt)                  # 03:49 to 04:32 UTC
python3 build/s11u/cmp.py build/s11u/cmp.json 12 <the 15 programs>                     # the driver's error lines with and without
```

Then locally `U/base_cmp.py` (the 15, appended, c23, `S/frozen/base`, two at a time) and `U/mapcmp.py --all` (the maps). Logs and
data: `U/run.log`, `U/cmp.json`, `U/base_cmp.json`, `U/check.log`.

## Cleanup

`s11-unit` removed, `~/cerastes-s11/unit-switch` deleted; zombies 0 before and after; box disk 453 GB used before, 452 GB after. The
lane `base` and `s11-check` untouched.
