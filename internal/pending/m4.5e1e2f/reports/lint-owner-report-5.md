# lint-owner report 5 (audit round LW: findings 1 and 2) -- lint-owner-3, 2026-12-01

SNAPSHOT: refs/tmp/e1e2f-lint42 (lane lint, `git status --short` empty, checked). md5: scripts/lint_viper.py `e827f39f20f5797777c03c1444dcbf39` (lint39: `bd13cec9...`), scripts/test_lint_viper.py `5da8fcd48071e762982d0a2a54e084e6`. lint_mutate.py, lintcmp.py and their tests unchanged. New fixtures: scripts/testdata/part_w/e1e2f_lw_{x3_global,x4_global_zero,shape_a_global_array,shape_b_formal_compare,y1_arrays_beside}.vpr(+.map) (c23 emissions; x3, x4 and the shapes are j2's re-emissions, x3/x4 byte-equal to the auditor's; y1 is the auditor's).
Both findings landed in ONE attempt. No amount, guard or kept-flag rule was touched (question 357).

## 1. Finding 1 (verified programs refused): fix (a) alone
Choice by the advisor's rule. edg-backend's shapes (build/e1e2f-lw-shapes, c23 and c++20, 8 files) linted under the base, lint39 and fix (a) (ran, lane lint, scratch lintshape.py):
| file | base | lint39 | (a) = lint42 |
|---|---|---|---|
| shape_a_global_array (x4's unit + `static struct P gpa[2]`) | clean | **2 problems** ("no single table's run holds them all", `program_start`, `GB_gp__0`) | clean |
| shape_b_formal_compare (`peek(struct P *p)` under owns(*p), compares `p->q` with null / old) | clean | clean | clean |
| x3_global (initialised) | clean | **1 problem** (line 63, `GB_gp__1`) | clean |
| x4_global_zero | clean | **1 problem** (line 55, `GB_gp__0`) | clean |
(both modes each: identical). Shape A is refused ONLY by the new lint (lint39); (a) clears it, so (a) alone is built and (b) (judge the loaded-type condition only for a group some run refuses) is NOT built: no shape remains that the base accepts and (a) refuses.
Change: `loaded_types` now counts a load only where the line uses the pointer as the root of a block: the first argument of `member(` or `block_of(` that is `<term>.v_ptr_struct_<id>_<tag>`; a row that only states or compares the value (`... == null`, `== loc(GB_g(), 0)`, a global's initial value), an `offset_of(...)` and an `acc(...)` cell load nothing. The root entry's own run must still clear every line of the group (unchanged: `authoritative` is untouched except for the new load set); the 433 twin `test_433_...` is unchanged and still green (the one-row shape "p fact + a Q load" is still refused with "no single table's run holds them all": that row uses `member(<term>.v_ptr_struct_Q, k)`).
Tests (WitnessTests, all green; 27 tests of the class OK):
- `test_lw1_a_global_whose_member_points_to_another_structure_type_is_clean`: the four fixtures x3, x4, shape A, shape B CLEAN.
- `test_lw1_program_starts_rows_of_such_a_global_are_still_judged` (the refused twin): x3's `gq0` length fact and its 3 quantified rows restated at 3 cells, rest intact: refused ("the row group of an array global in `program_start` (decision 0063 item 9)": the elements from 2 on have no value row). (My first twin, x4's `gp` restated at Q's 2, is CLEAN: a structure global's rows are tied by `program_start`'s own length facts, a group that reads no table, admission 1; it was discarded, not pinned.)
- `test_lw1_a_pointer_used_as_the_root_of_a_block_is_still_a_load` (`loaded_types` unit: `== null`, `acc(...)`, `offset_of(...) < 3` load nothing; `len(member(<term>.v_ptr_struct_0_Q, 1))` and `block_of(<term>.v_ptr_...)` load Q).
- Weakening check (scratch copy in the lane, removed): the old `loaded_types` makes 5 tests fail (the clean fixtures, the unit, the refused twin); restored.

## 2. Finding 2 (a dropped entry passes because a local array restates the count)
Change: `_ablated_texts` perturbs the clauses of every STRUCTURE-TYPED allocation, `_is_type_table_source`: `alloc_struct_<id>_<tag>` (as before) and the array allocations of structures `alloc_arr_struct_...` and `zero_arr_struct_...` (read from the readers: `lint_contract_length_counts` pins its counts from every `alloc_*`/`zero_arr_*` method; the ones that state `len(member(...))` of a STRUCTURE's elements are these; the row, matrix and scalar array allocations carry no structure-type table and ablating them would make the groups of scalar matrices "read a table" with no entry to give: not done, and the record says the same). The shape is not read.
Tests (fixture = the auditor's y1_arrays_beside c23 emission; M1/M2/M0 derived by single named edits, the 13 `requires`/`ensures` rows of `p` at `== 2`/`(j < 2)`/`(k < 2)` -> 3, which reproduces the auditor's M2 exactly outside its `assert` row):
- `test_lw2_the_witnessed_unit_with_local_arrays_beside_its_formals_is_clean` (y1 clean);
- `test_lw2_a_dropped_entry_is_refused_...` (M0_dropped: refused, "no type witness entry names `p_p__0`");
- `test_lw2_question_405s_mutant_cannot_pass_by_deleting_the_witness` (M2_restated_dropped refused; M1_restated, entry intact, still refused "its term's type witness names").
- Weakening check: with the old ablation both lw2 tests fail; restored.
- lintcmp of the auditor's probe set (below): M0, M1 and M2 are refused by lint42 (M0 and M2 are clean under lint39; the base accepts all three, as the audit said). The y2 control (no arrays) is unchanged (clean, no new line).

## 3. Proofs on the new snapshot
- Self-tests (ran, lane, 147 s): test_lint_viper.py **1477 tests OK** (1471 + 6: `test_lw1_*` x3, `test_lw2_*` x3), test_lint_mutate.py 33 OK, test_lintcmp.py 12 OK.
- lintcmp, base 8ae0d0f2 against lint42, over j2-regen, j2-vir, e1e2f-lw-probes (23 files: the auditor's x, x2, y, y2, w texts and mutants) and e1e2f-lw-shapes (8): TOTAL 11,318 files, **3 files newly refused, 17 new lines, 90 gone lines**.
  | corpus | files | base lines | new | new-not-in-base | gone | newly refused | newly clean |
  |---|---|---|---|---|---|---|---|
  | j2-regen | 7643 | 60 | 0 | 0 | 60 | **0** | 12 |
  | j2-vir | 3644 | 20 | 0 | 0 | 20 | **0** | 4 |
  | lw-probes | 23 | 32 | 39 | 17 | 10 | **3** | 0 |
  | lw-shapes | 8 | 0 | 0 | 0 | 0 | 0 | 0 |
  The 3 newly refused files are the auditor's MUTANTS, intended: y/M0_dropped.vpr (entry dropped, refused at f_fa__0's group), y/M2_restated_dropped.vpr (the same), y/M1_restated.vpr (restated, entry intact: the type table; the base accepts it). The 17 new lines are 7 in the mutants (M0 1, M2 1, M1 5) and 10 in x2/x6_garr_contract (3 lines per mode) and x2/x7_range (2 per mode): lines the NEW lint adds in files that the base ALREADY refuses ("`forall` outside the shapes of decision 0059", base: 4 lines each): 2 more `forall` lines per file (x6 lines 110, 165; x7 229/232) and 1 "no single table's run holds them all" line in `f_peek__0` (x6: `GB_gpa__0`, x7: `p_p__0`). These are the lines the audit's j2a already added (finding 1's "Related"); both programs verify and the base refuses them whatever the witness says, so no file changes status; they come from rows that DO use a loaded pointer as a block root. The 90 gone lines: the j2 80 as before + 10 in lw-probes (x3/x4's refused line and the older `guard` text lines).
- lintcmp lint39 against lint42 over the same corpora (informative): 0 newly refused files in j2 and shapes; in lw-probes 2 newly refused files (M0, M2, intended), 4 newly clean (x3, x4 in both modes), 2 new lines (M0's and M2's), 14 gone (x3/x4 and the shapes' lines).
- Plain lint and the batteries: see report 6 (phase B on lint42; the R3b figures `program_start` 0 of 238 and 0 of 430 are there).
- Not run in this slice: nothing else beyond report 6.

## 4. Open and for the orchestrator
- The pointer-form bound-local rows (report 3, admission, question 438 default) are untouched.
- x6/x7 (global array of P under a contract; a range atom over P) verify but the lint refuses them in the base already; fix is S9/M8's, not Part W's. With (a) the f_peek group of those texts is still refused by "no single table's run holds them all" (a loaded pointer used as a block root there): fail closed, as intended.
