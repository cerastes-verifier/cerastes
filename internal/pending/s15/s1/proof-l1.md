# Proofs for Commit 1 over snapshot l1 (edg-backend-c)

Snapshot `9f58a80e9f` (`refs/tmp/s15-s1-l1`), frozen `frozen/l1`, checkout `l1-wt`; baseline `base/` = `25b1b3e113`. Run 16:16Z to 16:34Z with `tools/proof.sh l1 l1-wt l1 8` (outputs `l1/`, logs `l1-logs/`).
All [R].

| Proof | Result |
|---|---|
| (a) self-test | 5414 lowering + 1709 rejection cases, 0 problems; `tools/cmpreg.py base/st l1/st`: all 10,734 baseline files byte-identical; 94 new files, all `cof_*` |
| (b) regeneration | 16626 expected, 16623 written, 3 missing (below); `tools/unfreeze.py base/vpr l1/vpr` (`edg-backend-c/unfreeze-l1.log`): 16516 baseline `.vpr` compared, 40 files of 24 programs changed, **0 not explained**, maps included; only in base 0; only in new 107 |
| (c) rejections | 6318 -> 6336 runs. Only in base: the 6 files that left `negative/` (plan's 4 flips + 1521's 2), 11 runs. Changed: `fnptr_cell_reject_const_struct_local.c` in both modes (L23 gone, L29 stays: 1521). Every other run identical in tag, line and raw text (`tools/cmptexts.py`: 6307 common, 2 differ, the struct_local two). Only in new: 29 new `const_obj_reject_*` tests. **No newly refused existing program.** |

## Table T-L: 24 changed programs, not 16
The 16 of `table-t-l.md` are all there. The other 8 are in `tests/run_contracts/`, which the prediction's scan did not cover: `atoms_after_unknown.cpp`, `atoms_after_unknown_cpp.cpp`, `old_logic.cpp`,
`refused/old_{argument,arm,cast,function,index}.cpp`. Each has a frozen local on a `const` line (`unfreeze-l1.log`: `const int p = 0`, `const bool flag = false`, `const int x = 0`, `const int a[4] = {..}`).
All 8 are `verified` with the base binary and with l1's (c++20, `edg-backend-c/rc/`). No changed program is without a frozen local.

## The 3 missing files and 4 header mismatches: new tests only
- c++20: `const_obj_local_copy.c`, `negative/const_obj_local_copy_wrong.c`, the example `const_objects.c`: `T m = c;` from a `const` structure (test-mutator's finding 1).
- `scripts/rejections.py` exits 1: four new tests print warnings their headers do not list, c23 (`negative/const_obj_reject_struct_result.c` L14 `useless_type_qualifier_on_return_type`;
  `..switch_first_array.c` L12, `..switch_first_init.c` L12 (two), `..switch_first_struct.c` L17: `declared_but_not_referenced`, `initialization_not_reachable`). test-mutator's files; the log is `l1-logs/rejections.log`.

## Limit
`unfreeze.py` does not see a local whose freeze is missing where no difference from the base text results: that is `lint_freezes`' to check.

## Snapshot l2 (`69cbcfd38b`, `frozen/l2`): the same proofs after the owning gate, il-analyst-c's `src/vir` fix and the C++ copy fix
- self-test 5439 + 1710, 0 problems; `base/st` (10,734) and `l1/st` (10,828) byte-identical inside it.
- regeneration: 16626 expected, 16626 written. Against base: the same 40 files of 24 programs, all explained. Against l1 (`edg-backend-c/unfreeze-l1-l2.log`): 16623 compared, only `const_obj_local_dynamic.c` differs (test-mutator split the source after l1); new: the 3 files that were missing.
- rejections: base to l2, only the 7 flips (6307 common raw texts, 2 differ: struct_local). l1 to l2, 5 raw texts differ, the 5 test files test-mutator edited. One header mismatch in the snapshot (`..switch_first_init.c`), its header and source changed in the tree since; `frozen/l2` prints what the header now says.
