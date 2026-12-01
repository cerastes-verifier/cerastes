# edg-backend report 5: the first interim joined proof, j1 (lane `work`)

2026-12-01. Second instance of the role. Nothing committed, no file of the worktree edited (only build/m4.5e1e2e/ files written).

## Result in one paragraph
**No unexpected difference.** Neutrality holds: 7,439 existing programs' `.vpr` and `.map` byte-identical to the baseline, none missing; 52 new entries (26 programs x 2 modes). VIR self-test: 3,391 lowering and 555 rejection cases, 0 problems; every one of the baseline's 6,702 files is present and byte-identical; 80 new files (40 new lowering cases). Rejections: the only differences are question 395's six files, the staging pin, and the four new cube pins; every new pin row has the tag and line its header registers. The staging pin's L25 is NOT flipped yet and now gives `unsupported_expression`, not the registered `unsupported_type` (details in step 5).

## Step 1: the gate checks
- `git diff --stat refs/tmp/e1e2e-j1 refs/tmp/e1e2e-edg3 -- src/backend`: `src/backend/encode.cpp | 2 +-` (1 insertion, 1 deletion) = the gate line (`kOpenDepth3 {true}` in j1, `{false}` in edg3; confirmed at line 10492 of each blob and in the lane's tree).
- `git diff --stat refs/tmp/e1e2e-j1 refs/tmp/e1e2e-il11 -- src/vir src/viper`: empty.
- j1 = d9d0ae644bda24bce8f63e66c95e3ad949f0c9d9.

## Step 2: ship and build (lane `work`)
- `. build/m4.5e1e2e/box.env && scripts/box_lane.sh ship work refs/tmp/e1e2e-j1`: bundle 1 s, copy 5 s, fetch 3 s. HEAD d9d0ae644b, `git status --short` empty.
- `scripts/box_lane.sh build work`: rc 0, 50 s (log build/m4.5e1e2e/logs/j1-build.log). The lane's build/ subdirectories (e1e2e-frozen, e1e2e-lint0, e1e2e-lintcorpus, e1e2e-cube, m4.5e1e2e-s0, e1e2e-tm) untouched. Box load 60 to 78 during the runs.

## Step 3: neutrality (regen and vprdiff)
- `python3 scripts/regen_vpr.py --out build/e1e2e-j1/regen -j 32`: run 20261201T020806Z-cf0a3587, **7,491 files expected, 7,491 written, 0 missing** (19 s). (Baseline: 7,439.)
- Baseline copied inside the box (`cp -a` from lane base's `build/e1e2e-base/regen` and `.../vir` into `work/build/e1e2e-j1/base/`; lane base only read).
- `python3 scripts/vprdiff.py build/e1e2e-j1/base/regen build/e1e2e-j1/regen`: **"52 entries only in new ... compared 7491 entries (7439 in both): 7439 identical, 0 differences; 0 allowed, 0 unexpected"**, exit 0. Entries only in the base: 0 (`comm` over the two `.vpr` lists, build/e1e2e-j1/only-base.txt empty).
- The 52 new entries (26 programs, each in c23 and c++20, count by name in the lane's `build/e1e2e-j1/only-new.txt`):
  - tests/memory/ (10 programs): matrix_depth3, matrix_depth3_address, matrix_depth3_cells, matrix_depth3_init, matrix_depth3_lent_back, matrix_depth3_loop, matrix_depth3_matrix_pass, matrix_depth3_row_pass, matrix_depth3_sequencing, matrix_depth3_shapes (all `.c`).
  - tests/memory/negative/ (16 programs, those that reach Viper): matrix_depth3_address_past, matrix_depth3_address_wrong, matrix_depth3_cells_wrong, matrix_depth3_index1_high, matrix_depth3_index2_high, matrix_depth3_init_wrong, matrix_depth3_lent_kept_lifetime, matrix_depth3_loop_unwritten, matrix_depth3_loop_wrong, matrix_depth3_matrix_pass_past, matrix_depth3_row_pass_past, matrix_depth3_sequencing_unsequenced, matrix_depth3_shapes_wrong, matrix_depth3_unwritten, matrix_depth3_wrong, matrix_member_split_cell_wrong.
  - Not among them (rejected tests, no Viper): matrix_depth3_reject_address, matrix_depth3_reject_null_test, matrix_depth3_return_local_address, matrix_depth3_sequencing_same_cell. (`matrix_member_split_cell_wrong.c` is not a cube test by name; it is new in the tm-b2c tests and reaches Viper: noted only because its name does not start `matrix_depth3`.)

## Step 4: the VIR self-test
- `build/cerastes-vir-selftest build/e1e2e-j1/vir`: rc 0, **"3391 lowering cases written to build/e1e2e-j1/vir, 555 rejection cases checked, 0 problems"** (baseline: 3,351 / 554).
- Comparison with the baseline's `build/e1e2e-base/vir` (6,702 files = 3,351 x 2): j1 has 6,782 files. **Only in base: 0. Differing (cmp) among the 6,702 common files: 0.** Only in new: 80 files = 40 cases, all named `e1e2f_cube_*` (listed in build/m4.5e1e2e/logs/j1-step34.txt): address_one_past_the_row, address_past_the_cube_fail, address_past_the_matrix_fail, address_past_the_row_fail, alloc_vacuity_fail, first_index_high_fail, initializer_cells_are_distinct, initializer_wrong_{cell,matrix,row}_fail, local_pick, local_pick_wrong_fail, loop_entry_row_kept_fail, loop_nested_{body_vacuity,reads,vacuity,wrong_fail}, loop_third_index_high_fail, loop_uninitialized_read_fail, loop_write_keeps_flags, loop_write_loses_values_fail, matrix_to_a_reads_callee(+_wrong_value_fail), matrix_too_many_rows_fail, row_kept_fail, row_range_past_the_row_fail, row_to_a_range_callee, rw, second_index_high_fail, seq_only_the_third_index_known_fail, seq_other_{first,second,third}_index, seq_unknown_indexes_fail, third_index_high_fail, unatomed_q_write_fail, uninitialized_read_fail, zero_fill(+_wrong_fail), zero_vacuity_fail.
- The il-analyst's report 2 lists the older cases changed ("Older cases re-pointed or removed (by name)"): removed rc `e1e2e_rej_matrix_depth3_local`, re-pointed rc `arr_rej_array_of_arrays_local` (depth 4 now). Both are rejection cases, which the self-test checks in memory and writes no file for, so they do not show among the files; the rejection count 554 -> 555 is consistent with that (-1 removed, +2 new rc). I did not compare rejection case names (no per-case output exists); only the counts.

## Step 5: rejections
- `python3 scripts/rejections.py build/e1e2e-j1/rej.txt --base build/e1e2e-j1/rejected-base.txt -j 32` (base = build/m4.5e1e2e/s0/rejected-base.txt, 4,039 lines, copied to the lane). rc 1 (it exits 1 on any difference, and on the staging pin's header mismatch). **2,711 runs, 4,061 lines** (base 2,701 / 4,039; +10 runs = 4 new files x 2 modes + the two new Linux `assert` files; +22 lines net, see below). The out-file is build/e1e2e-j1/rej.txt, the log rej.log.
- The differences are exactly:
  (a) **Question 395's six files**, as the test-mutator's report 3 lists them: `matrix_row_truth_const.cpp [c++20]` loses `array_address_null_test` at 223, 385, 547, 709, 871, 1011; `matrix_row_truth_const_c.c [c23]` loses `unsupported_expression` at 298, 460, 622, 784, 946, 1086; added `matrix_row_truth_const_assert_linux.cpp [c++20]` with `array_address_null_test` at 27, 37, 47, 57, 67, 77; added `matrix_row_truth_const_assert_c_linux.c [c23]` with `unsupported_expression` at 34, 44, 54, 64, 74, 84. The six files are the two originals, the two Linux files and the two `platform: macos` files; the macOS pair is not run on the box (the tool's note), the other four match the report's rows one for one.
  (b) **tests/memory/negative/matrix_reject_slice4_staging.c**, both modes: base rows `unsupported_type` at L20 and L25 become two `unsupported_expression` rows at L25 and nothing at L20. L20 (the local cube) has no row now, as the header says. **L25 is not flipped: the header still registers `rejected cerastes-unsupported_type @ L25`; the tool gives (c23 and c++20) two errors at L25, both `cerastes-unsupported_expression`**: (1) "'a' is a pointer to int[3][2] (decision 0064 item 13: a pointer to an array is the type of a row parameter and of nothing else) (a row parameter's copy is read only as the base of an element) is not supported by "cerastes verify" (decision 0012)", (2) "parameter 1 of 'row3' is a pointer to int[3][2] (decision 0064 item 13: ...) is not supported ...". rejections.py reports this as a MISMATCH with the header in 2 runs (c23, c++20): it is the only MISMATCH of the run. Nothing is reported at L30, 35, 44, 52 (their rows were lifted earlier; consistent with the header).
  (c) **The new cube pins**, each row against its header:
  - matrix_depth3_reject_address.c (c23, c++20): `unsupported_type` at L14, L22, L29 = header (L14, L22, L29), tag and lines match.
  - matrix_depth3_reject_null_test.c: `array_address_null_test` at L15, 21, 28, 34, 41 = header, match.
  - matrix_depth3_return_local_address.c: `return_local_address` at L14, L20 = header `rejected` rows (the header's two `frontend-warning returning_ptr_to_local_variable` rows are checked by the tool's header comparison; no mismatch listed), match.
  - matrix_depth3_sequencing_same_cell.c: `unsequenced_modification` at L11 = header, match.
  All in both modes. No other test differs. (The MISMATCH list of the run is only the staging pin's two runs.)

## Step 6: VIR_CASES_MIN
Not changed in the worktree (scripts/check.sh line 104 is `VIR_CASES_MIN=3351` there). **At this snapshot it must become 3391** (the self-test states 3,391 lowering cases, the il-analyst's count).

## Step 7: the lane's state at the end
Lane `work`: HEAD d9d0ae644b (refs/tmp/e1e2e-j1), `git status --short` empty, build clean and current (gate TRUE in the lane's tree), nothing running. Extra files I put in the lane's ignored build/: e1e2e-j1/ (regen, vir, base/ copy of the baseline's regen and vir, rej.txt, rej.log, vprdiff.log, lists) and three small scripts e1e2e-j1run{,2,3}.sh. A temporary /tmp/s4.cpp made in the container was removed. The test-mutator may use the lane now (builds held). Lanes `il`, `audit`, `base`, `edg` not touched (base only read for the baseline copy).

## What did not run
`run_tests.py` (the test-mutator's), the lint, `check.sh`, `format.sh --check`, any Silicon run of a cube program (the 26 new programs were produced by regen, which runs the front end and writes Viper; verdicts are the test-mutator's), a per-name comparison of rejection cases of the self-test (only counts), the macOS-only files.

## Files
build/m4.5e1e2e/logs/j1-build.log, build/m4.5e1e2e/logs/j1-step34.txt (new-program list, VIR file comparison), build/m4.5e1e2e/j1run{,2,3}.sh (host copies of the lane scripts); in lane `work` build/e1e2e-j1/. State file: build/m4.5e1e2e/edg-backend-state.md.
