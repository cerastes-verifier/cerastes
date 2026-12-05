# lint-owner report 3 (session 5, instance 3)

Files changed (mine): scripts/lint_viper.py, scripts/test_lint_viper.py, scripts/testdata/heap_views/ (10 fixtures changed, 1 pair added; below).
No commit, no git command, no src/ tests/ doc/ edit. edg-backend-5's one-line change (`... is M8's, record 0065 item 1`) is still in lint_viper.py. Scratch: build/m4.5e2/s5/lint3/ (logs, mut.py, one regenerated emit). One stray `heap_array_first_slot.vpr(.map)` that `build/cerastes verify --keep-vpr` wrote into the worktree root was moved into build/m4.5e2/s5/lint3/fs/. (`p1.vpr`, `p1.vpr.map` in the root are earlier, not mine.)

## Results (ran)
- `python3 scripts/test_lint_viper.py`: **1,696 tests OK** (was 1,662; +34), 381 s. `test_lint_mutate.py` 59 OK, `test_lintcmp.py` 12 OK.
- lint over `build/vir-selftest/*.vpr` (4,166 files; the glob, since the directory form says "no MANIFEST", the only problem it ever printed): **clean**. Before the guard admissions: 70 problems in 10 h1c_* files.
- lint over `build/m4.5e2/s5/regen3` (8,308 files): **clean**. `build/m4.5e2/s4/final/regen` (8,188): **clean**. `build/m4.5e2/s4/final/vir/*.vpr` (4,111): **clean** (unchanged verdicts). `build/m4.5e2/s5/audit-H1r/n5*.vpr`: **3 files clean** (n5 had 7 problems before).
- Not run: check.sh, run_tests.py, any Silicon.

## 1. G2: the whole-block free view's exact reason text (array_view_problem, not counted)
The view's trusted-contract tag must END with ``; typed view: the whole block of `T` elements, every element owned (decision 0065 item 17)`` (WHOLE_BLOCK_FREE_TAIL_RE), exactly one `typed view:` in the reason, T a C spelling of the view's element suffix (ARRAY_VIEW_TYPE_NAMES: int: int, signed int; uint: unsigned int, unsigned, uint; long: long, long int, long long...; and so on; fail closed on anything else, e.g. `unsigned int` on an int view). The old one-object text (`one int (4 bytes), decision 0047`, `one int, decision 0047`) and the helper's `an array of `int`, length-generic, record 0065 item 17` on a whole-block view are refused ("its tag does not end with the whole-block view's own text").
One-cell free view (lint_views, when the older rule accepted it): refused if its tag contains `whole block`, `item 17` or `length-generic` ("the view owns one cell"); its old text is not otherwise pinned (it never was).
The counted malloc view's tag (`an array of `int` of n elements, record 0065 item 16`) is still not pinned by the lint (as before; not asked).

Fixtures regenerated from real emitted text (the free view's tag line; all other lines byte-identical where the real file is the same case):
- free_array_int.vpr: the free view taken from build/vir-selftest/h1_counted_view_roundtrip.vpr (tag line replaced; view lines identical).
- copied whole from build/vir-selftest: array_rows.vpr <- h1_counted_view_roundtrip, array_rows_expr.vpr <- h1_free_interior, loop_place_fill <- h1c_fill_loop, loop_place_owner_ad <- h1c_owner_unmentioned_beside_range_place, loop_place_range_param <- h1c_copy_from_range_param_past, loop_place_read <- h1c_fill_read_quantified, loop_place_two_blocks <- h1c_two_blocks (this one also carries the new null-tested guards; the .map files were already byte-equal).
- array_borrow.vpr: no matching real case any more (h1_free_partial_range is a changed program); only its tag line replaced by the real text.
- malloc_counted_size_t.vpr: re-emitted by `build/cerastes verify tests/memory/heap_array_first_slot.c --keep-vpr` (run, 3.9 s, load 2.5); differs from the old fixture in the tag line only; map byte-equal.
Test helper `retype` now also retypes the tag's `int`.

Twins (ArrayViewTests): fixture carries the exact text; old texts (3) on a whole-block view refused; 9 near-miss texts (item 16 for 17, missing `every element owned`, `one element owned`, no backticks, trailing text, empty type, `a block of`, a second `typed view:` after and before the tail) refused; no `; typed view:` at all is the "not as a typed view" refusal; wrong element names (6) and every spelling of every suffix accepted/another type's name refused (6 suffixes); the new text and the length-generic text on three one-cell views (free_int, free_struct_two, vlibc_free_int) refused.

## 2. Added at the orchestrator's request: the null-tested disjointness conjunct (loop_place_guard_problem)
Admitted: after the token ghost, `(O != null) ==> (block_of(X) != block_of(B))` with O not B and O one of the pair (the other root; il-analyst-8 issue 1, Condition (b)). New: LOOP_DISJOINT_NULLSAFE_RE. Any other null-test variable, the antecedent on B, `==`, `||` (either sense), a missing block test, `&&`, a negated-equality body, an unrelated pair: refused.
Twins (LoopPlaceTests, fixture two_blocks): 9 refusals (antecedent on B, on an unrelated variable, wrong pair, `== null`, `==> true`, two `||` forms, `&&`, negated body); `weak` in the existing guard-extension twin updated to the emitted new text (no `expect:` involved).

## 3. Added at the orchestrator's second request: the structure-part form (audit H1r issue 1)
Admitted additionally: `(R != null) ==> block_of(B) != block_of(T)` where T is a local whose EVERY assignment in the method is exactly `loc(member(R, i), j)` (member chains allowed) with that same R, each before the loop's `while`, and R is the null-tested name (`loop_part_bounds`, the `bounds` parameter). Nothing wider: the antecedent naming T itself is refused ("the bound snapshot of a structure's part"), another variable, a bound assigned from another root, from a block, from a variable, from a call, a second assignment of another kind, no assignment, or an assignment at or after the head, a pair that does not contain B.
Fixture: loop_place_struct_part.vpr(+.map) = build/m4.5e2/s5/audit-H1r/n5_struct_part_maybe_null.vpr(+.map) (the emitted file). Twin test `test_the_null_test_of_a_structure_part_is_its_root_and_its_bound_comes_from_it`: 8 guard refusals, 5 bound refusals + the no-assignment one.

## Weakening check (ran, scratch: build/m4.5e2/s5/lint3/mut.py, results mut.log)
16 mutations of the new code, each applied to scripts/lint_viper.py in place and the ArrayViewTests + LoopPlaceTests re-run, the file restored after each: 15 KILLED. One survivor, `nullsafe body unchecked`, is an equivalent mutant of my own construction (the replaced expression gave the same result); no test gap. A real survivor of the first round (the second `typed view:` after the old text, `several typed view words`) was closed by one more near-miss text; a second (a pair without B but a valid part bound) by one more twin.

## Open / for the orchestrator
- Fail closed throughout; nothing unsound found. The guards are loop invariants Silicon checks, so the lint's pin is shape-only.
- The self-test helper `heap_free_array_view` (selftest_cases17.inc) still carries the superseded `length-generic` text (the lowering overrides it): not mine, harmless now.
- The counted malloc view's tag text is not pinned by the lint (the same family as G2, if the auditor wants symmetry): not changed, not asked.
- Not done by the lint (record 0067: Silicon mutation check's): that an emitted free view HAS the whole-block text is pinned; that a row exists is not.
