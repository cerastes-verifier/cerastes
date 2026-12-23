# il-analyst report 3 (M4.7 session 3, step B: the lint's mark and question 737)

## Outcome
Both lowering changes are in the tree, built, and behave as specified. Nothing committed.

## Files (mine, for Commit 4)
- `src/vir/lower.cpp`: (1) the lines of every clause the typedef writes, on `fnptr_call_<k>` and `fnptr_ext_<k>`, are marked;
  (2) `may_cover`: a dispatcher is treated as a method without a body (question 737).
- `src/vir/check.cpp`, `check.h`: `vir::type_clauses` (check_program's own `split_implicit`, less `fp != NULL`): the mark uses it,
  so "written clause" has one definition.
- `src/vir/lowered.h` (`LClause::type_clause`), `src/viper/emit.cpp` (appends ` // cerastes:type-clause`).
- `src/viper/selftest_cases75.inc`: `sel_slot_type`, `sel_slot_static`, cases `fnptr_ct_static_apart`, `fnptr_ct_static_handed`.
- `internal/encoding.md`: the "Covers" bullet (it still said the dispatcher keeps the cover it had) now states 737 and the mark.
  (Beyond the one sentence the briefing gave me; say if it is yours.)

## Checks [R]
- `cerastes-vir-selftest` (`il-analyst/selftest-b/`): "4869 lowering cases ..., 1492 rejection cases checked, 0 problems".
- Silicon, one at a time: `fnptr_ct_static_apart` "finished verification successfully" (the caller has `check(p != &s)` and then
  `put(p)`); `fnptr_ct_static_handed` "1 error ... Assertion v_x__1 != v_p__2 might not hold (@256)", its expected line.
- The emitted `ensures` of the type: in `_apart` it has no cover condition; in `_handed` it has `!(loc(GB_give__n__0(), 0) == res)`.
  Not shown by ablation (no rebuild without the `may_cover` line).
- Marks: `fnptr_int.vpr` lines 9, 11, 17, 20; a plain type's file has none.
- `lint_viper.py` (lint-owner's current one, CERASTES_JOBS=1) on the ct, struct, `fnptr_int` and `fnptr_cell_owns` files:
  "11 files clean".
- Existing tests, HEAD (d38b89dc binary) vs step B (`cmp3.out`, `cmp3b.out`): 100 files, 0 differences. In the first pass 15 runs
  exited 126 because another agent relinked `build/cerastes` mid-run; those 8 files, rerun on a copy of the binary: "16 runs,
  differences 0". That copy also held the other agent's uncommitted Part B edits in `src/backend/`.
- `scripts/format.sh --check`: "140 files conform".
- Not run: `run_tests.py`, the test-mutator's untracked tests, C tests of contract types (no reader in my binaries when checked).

## For others
- lint-owner: `interface-notes.md` written; re-emit the four fixtures.
- 736's `c3b/` files differ from HEAD (Commit 3) only by 736 [R: diff], so they can be taken whole. The tree's `encode.cpp` and
  `internal/encoding.md` now also hold another agent's uncommitted Part B work.

## Processes
None left running (mine). No `git` write.
