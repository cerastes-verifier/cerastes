# test-mutator-e report 1: the mutation lane before Commit 2, and the lint reshaping (2026-12-22, about 07:30Z to 08:30Z)

## Outcome
**The lane is done. No wrong program found, and no row that nobody needs.** 18 NEW (class, row shape) groups stay unkilled; each has a
reason below (equivalent or covered). **Five of them (V197, V199, V200, V203, V204) are item 8's own rows**, so under advisor report 5
("an 'equivalent' verdict on a row of item 8's own") they go back to the advisor before landing. The four lint-red tests are reshaped and
the lint is clean over the whole new and changed test set. One new twin pair.

## Counts [R]
- 107 must-fail tests (the 98, the 8 `enum`/`sign`/`leaf_kinds_enum` `_checked` written during the run, and my new one), 999 valid mutants
  and 4 invalid. Survivors 889, killed 110 (46 lost, 58 verified, 6 new error). No base differs.
- 233 groups, 190 unkilled: **18 NEW**, 172 old (M4.8's list). Table: `test-mutator-e/mutate-owed.md`; data `test-mutator-e/slices/*.jsonl`.
- Inputs are current: all 213 Viper files regenerated at the end (frozen x3) were byte-identical to what the lane ran on; every
  untracked `error` test under `tests/memory/negative/` was in the lane (at about 08:22Z).
- Invalid (the mutant's error does not map), all `conjunct-dropped`: `owning_field_cover_static_leak.c` V272,
  `static_local_ext_owning_fresh_dropped.c` V216, `..._owning_not_handed_out_dropped.c` V132, `fnptr_static_owning_not_escaped_dangling.c` V91.
- The viper tool has no `--resume`: I sliced the test list instead (`test-mutator-e/slice.sh`). Some slices passed the shell tool's 180 s
  and were moved to its background; I waited for each, none was left behind.
- `static_local_ext_leaf_kinds_checked.c` changed under the run (test-mutator-f): rerun on its new Viper, as were the three reshaped ones.

## The 18 NEW groups
| Groups | Rows | Why no twin |
|---|---|---|
| 1 (item 8) | V197 `loc(member(p,0),0) != loc(<static>(),0)`, the address row: a structure argument's member against a scalar `static` (`consume_*`) | Cannot fail in a reachable program: an object's member is not a complete `static` scalar, and every other cell of the argument is separated by permission. [I] only `if (&p->v == where())`, a branch no run reaches, would make it the one failing row: not written. |
| 4 (item 8) | V199, V200, V203, V204, the lent amount's rows (`consume_loop_twice` and others) | Covered. `< write` and both sum rows are arithmetic consequences of the form `(perm - own share) / 3`. `none < amt` can fail only when the block has no liveness beyond the caller's share of the `static` local, that is a dead object (the cell rows before it fail) or the local itself (the address row fails). |
| 11 | `address_arg_member.c` V71 (2), V72 (2), V77, V93, V94, V97, V98; `address_arg_reads.c` V104, V105: the written atom's rows for `&st.a` / `&st` | Cannot fail: the address of a `static` local or its member is non-null and in bounds by construction, its block is always alive, and the amount and sum rows follow from that. Old row families, new only by the argument's text. |
| 1 | `address_arg_array.c` V70, `bound-widened` | Equivalent: the first `<` is a premise under the negation (`0 < count`), widening it only makes the row stricter. |
| 1 | `loaded_other_type_checked.c` V166, `perm(..v_long) > none` | The check's read permission, given by `get`'s `ensures`: cannot fail here; M4.5's read row, new only by the field `v_long`. |

**Behind both item 8 families Viper refuses anyway** [R]: the callee requires `none < amt < write` and the atoms' `acc`
(`consume_loop_twice.c.c23.vpr` lines 37 to 46), so a dropped row gives at worst an `internal` error, never a proof. Seen directly: the address
row of the new twin, dropped, leaves `f_obj_delete__0`'s precondition failing (`insufficient permission to access ... spare`, mapped
`internal`; `test-mutator-e/drop.py`).

## The new twin pair (not a NEW group: a gap the lane's tests did not reach)
No must-fail test had the address row as the only failing row of a call that takes an object for good.
- `tests/memory/static_local_ext_consume_live_alias.c` (verified, `native-ok`).
- `tests/memory/negative/static_local_ext_consume_live_alias_static.c` (`permission` L31): differs by `live(p)` for `owns(*p)` (and no
  marker). `where()` may have returned `spare`, `live(p)` pays the liveness, `abort` ends the path: only the address row reports.
  Its mutant without that row is killed (the expected error is lost).

## The lint reshaping (coordinator's message) [R]
No unit holds a `static` scalar array beside a `static` structure now; expectations keep their category (lines moved).
- changed: `negative/static_local_ext_address_arg_array.c` (L15), `_element.c` (L15), `_member_element.c` (L21, twin line changed),
  `static_local_ext_address_arg_array_internal.c` (element and whole array).
- new: `static_local_ext_address_arg_member_element_internal.c` (the member element positive, split off).
- All three forms keep a must-fail and a must-verify test. The lane ran on the new Viper of the three.

## Checks [R]
- The seven files above (five reshaped or split, two new), singly, c23 and c++20, on frozen x3 (at writing) and again on **frozen x5**:
  14 of 14 as expected, 0 warnings. The three positives compile with gcc and clang, C23 and C++20, `-Wall -Wextra -Werror`.
- `lint_viper.py` (W's, `CERASTES_JOBS=1`) over **every new or changed `.c`/`.cpp` under `tests` and `doc` against bd865404** (231 files,
  a superset of x3..c2), Viper regenerated with **x5**: **398 files clean**.
- `run_tests.py --check-headers`: 11412 of 11412 ok (the twin rule is in it).
- Not run: `run_tests.py` on tests, `build_docs.sh`, `test_run_tests.py`.

## For the orchestrator
1. **The object needs these:** the 4 changed and 3 new files above (c2 has the old four; the three new ones are not in it). Paths under
   `tests/memory/`.
2. **The advisor:** the five item 8 groups.
3. A note, fail closed, seen while writing the twin [R]: beside a handed-out `static struct obj`, `obj_delete(obj_new())` (both declared
   only) is a `permission` error at `obj_delete`, because `obj_new` may return the local. It follows from item 8; if the page's list of
   costs does not say it, it could.
