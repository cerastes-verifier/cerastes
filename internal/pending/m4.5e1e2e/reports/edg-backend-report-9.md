# edg-backend report 9: the second interim joined proof, j2 (lane `work`)

2026-12-01. Nothing committed, no worktree file edited.

## Result in one paragraph
No unexpected difference. Neutrality holds against the baseline (7,439 identical, none missing). Against j1's own regeneration 7,489 of 7,491 are identical; the two that differ are `matrix_depth3_shapes_wrong.c` in both modes, and the cause is the TEST FILE (tm-e5 changed its return line), not the encoder or the lowering: j1's and j2's self-test output are byte-identical for every j1 case. VIR self-test 3,498 / 571 / 0 problems. Rejections: identical to j1's record. The lint is clean: 7,511 files over the regeneration, 3,498 over the self-test output, 0 problem lines each.

## Step 1: gates
- `git diff --stat refs/tmp/e1e2e-j2 refs/tmp/e1e2e-edg3 -- src/backend`: `encode.cpp | 2 +-` (1 insertion, 1 deletion) = the gate line (`kOpenDepth3 {true}` in j2, line 10492).
- `git diff --stat refs/tmp/e1e2e-j2 refs/tmp/e1e2e-il47 -- src/vir src/viper`: empty.
- j2 = 0bf07db5879236b17559216fd5b5b75795dd0f2c.

## Step 2: ship and build (lane `work`)
`box_lane.sh ship work refs/tmp/e1e2e-j2`: HEAD 0bf07db587, `git status --short` empty. `box_lane.sh build work`: rc 0, 48 s. The lane's build/ subdirectories untouched (j1's build/e1e2e-j1/ stays and served as the j1 comparison).

## Step 3: neutrality
- `regen_vpr.py --out build/e1e2e-j2/regen -j 32`: **7,511 expected, 7,511 written, 0 missing** (27 s).
- `vprdiff.py` against the baseline (`build/e1e2e-j1/base/regen`, the copy of lane base's regen): **7,439 identical, 0 differences**, 72 entries only in new (36 programs x 2 modes).
- The new programs, 36: j1's 26 (10 `tests/memory/matrix_depth3*` and 16 negative: see report 5) plus **the ten the first audit asked for** (all reach Viper, each in both modes = 20 entries): `tests/memory/matrix_depth3_alias_disjoint.c`, `tests/memory/matrix_depth3_loop_reach.c`, `tests/memory/matrix_depth3_sequencing_leading_indexes.c`, and negative: `matrix_depth3_alias_cell_matrix.c`, `matrix_depth3_alias_cell_row.c`, `matrix_depth3_alias_row_matrix.c`, `matrix_depth3_alias_two_matrices.c`, `matrix_depth3_alias_two_rows.c`, `matrix_depth3_loop_reach.c`, `matrix_depth3_sequencing_leading_indexes.c`.
- `vprdiff.py` against j1's regeneration (`build/e1e2e-j1/regen`): 7,491 in both, **7,489 identical, 2 differences (UNEXPECTED by the tool)**: `tests/memory/negative/matrix_depth3_shapes_wrong.c.c23` and `.c++20` (vpr and map). Cause, checked: `git diff refs/tmp/e1e2e-j1 refs/tmp/e1e2e-j2 -- tests/memory/negative/matrix_depth3_shapes_wrong.c` shows tm-e5 changed one line of the test (`return a[0][0][l];` became `return a[0][0][l] + b[0][j][l];`), so its Viper differs by construction. No other cube program's Viper changed between il11 and il47: every j1 cube program (including all 26 of report 5) is identical in j2. Nothing needs a re-run except that test, which the test-mutator already owns (its expectation is the test's own).

## Step 4: VIR self-test
`cerastes-vir-selftest build/e1e2e-j2/vir`: rc 0, **3,498 lowering cases written, 571 rejection cases checked, 0 problems**. Files: baseline 6,702, j2 6,996 (= 3,498 x 2); only in base 0; **differing among the baseline's files 0**. j1's output (6,782 files) against j2's: none missing, none differing (the 214 extra files are il47's 107 new cases).

## Step 5: rejections
`rejections.py build/e1e2e-j2/rej.txt --base build/m4.5e1e2e-s0/rejected-base.txt`: 2,711 runs, 4,061 lines, rc 1 (differences plus the staging pin's header mismatch, as in j1). The differences are exactly j1's: question 395's six files (the two originals, the two Linux files; the macOS pair not run here), the staging pin (L20 gone, L25 two `unsupported_expression` rows, MISMATCH with its header in 2 runs), the four cube pins (matrix_depth3_reject_address, _reject_null_test, _return_local_address, _sequencing_same_cell). **`rejections.py ... --base build/e1e2e-j1/rej.txt`: "identical to build/e1e2e-j1/rej.txt"** (4,061 lines): so no new rejection file and no other change. The ten audit twins are not rejections (all ten reach Viper, step 3).

## Step 6: the lint (the lane's own tree, scripts/lint_viper.py of j2 = tm-e5's)
- over `build/e1e2e-j2/regen` (directory form): **"lint_viper: 7511 files clean"**, rc 0 (the shape (ii) rules and cube rules accept all of j2's Viper).
- over `build/e1e2e-j2/vir/*.vpr` (glob form): **"lint_viper: 3498 files clean"**, rc 0. Problem lines: **0 and 0**, as expected.
(outputs: lane build/e1e2e-j2/lint-regen.txt, lint-vir.txt.)

## Step 7: VIR_CASES_MIN
Not changed in the worktree (scripts/check.sh line 104 still `3351`). **At this snapshot it must become 3498.**

## Lane `work` at the end
HEAD 0bf07db587, `git status --short` empty, built (gate true), nothing running. Extra files in the lane's ignored build/: build/e1e2e-j2/ (regen, vir, logs, lists), build/e1e2e-j2run.sh, build/e1e2e-j2lint.sh. Lanes `il`, `audit`, `base`, `edg` untouched (`edg` is on a clean edg3).

## What did not run
`run_tests.py` (the test-mutator's), `check.sh`, `format.sh --check`, any Silicon run of the new programs (regen writes Viper only), the lint of the il81 snapshot (that is the measurement of report 8, not part of j2).
