# test-mutator report 5: the joined snapshot j1 (d9d0ae64): the lint and the cube's 30 tests

Lane `work`, HEAD d9d0ae644b (refs/tmp/e1e2e-j1), `git status --short` empty before and after every run below. Box load 55 to 100 (other users' CI). No expect line was edited; no file under tests/ was touched in this turn.

## LEAD
1. **The lint is clean on j1's text, loops included.** `lint_viper.py` over build/e1e2e-j1/regen (all **7,491** files): **0 problem lines**; over build/e1e2e-j1/vir (**3,391** files): **0**; `scripts/test_lint_viper.py`: **1,370 tests OK** (77.6 s). The 26 cube programs x 2 modes in the regeneration are the first C-level cube text with LOOP rows (matrix_depth3_loop, _loop_wrong, _loop_unwritten): the lint accepted them with no change to a rule. As B2's proof, I mutated every three-binder quantified row of all 28 cube programs' C-level Viper in j1's regeneration (third range +1, one line at a time): **1,224 mutants, 1,224 refused** (ensures 276, assert 444, exhale 380, requires 48, **invariant 76**) (`build/m4.5e1e2e/b2/mutate_j1.py`).
2. **The cube's 30 tests, both modes, one invocation: 102 runs passed, 2 failed** (the failures are one file in two modes; the 4 `native-ok` compilers' runs 20 clang + 20 GCC all passed). 29 of 30 files pass as registered, both modes: every twin fails at the registered line with the registered category, every positive verifies, every pin gives its rows. **No file is class (b)** (no twin verified, no positive errored).
3. The one failing file, `tests/memory/negative/matrix_depth3_shapes_wrong.c`, is **class (c), a test-side defect**: the designed error is exactly as registered (`out-of-bounds: writes b[0][j][l], whose third index may be outside b[0][j]` at L14, both modes), but the program never reads `b`, so the front end warns `#550 variable "b" was set but never used` at L12 and the harness refuses a warning in a run that reached Silicon. Not a finding about the lowering. Proposed correction (NOT made): change line 15 `return a[0][0][l];` to `return a[0][0][l] + b[0][j][l];` (a read of `b` after the failing write; the path ends at the failing row, so the program still has exactly one error; line numbers do not move, no `expect:` line changes, the header stays true). Alternative if you prefer registering the warning: `// expect: frontend-warning set_but_not_used @ L12` as a new row (a question-160 correction).
4. **Times.** The harness prints no per-test time and I ran the 30 files once, as ordered. The whole invocation (104 runs, `-j` default) took **27 s wall** (run id 20261201T021152Z; the output file's last write was at 02:12:19, the first of build/vpr's MANIFEST at 02:11:52, load average 55 at the start): so **no test took more than 27 s; none is over 60 s**. A per-test table would need 30 single-file runs; say if you want it (the cost restructure to `[2][2][2]` is the likely reason the unrestructured 125 to 190 s did not recur).

## Table (mode, result), the harness's own lines
All rows `PASS` in both `c23` and `c++20` unless marked; positives also `PASS` under native-ok for clang and GCC in both modes (20 + 20 runs).
| file | result |
|---|---|
| matrix_depth3.c, _address.c, _cells.c, _init.c, _lent_back.c, _loop.c, _matrix_pass.c, _row_pass.c, _sequencing.c, _shapes.c (10 positives) | PASS x2 modes + native-ok |
| negative/matrix_depth3_wrong.c, _index1_high.c, _index2_high.c, _unwritten.c, _init_wrong.c, _address_wrong.c, _address_past.c, _cells_wrong.c | PASS x2 |
| negative/matrix_depth3_row_pass_past.c, _matrix_pass_past.c, _loop_wrong.c, _loop_unwritten.c, _sequencing_unsequenced.c, _sequencing_same_cell.c, _lent_kept_lifetime.c | PASS x2 |
| negative/matrix_depth3_reject_address.c, _reject_null_test.c (five rows), _return_local_address.c (two rows + two warnings) | PASS x2 |
| negative/matrix_member_split_cell_wrong.c (S5 finding 5) | PASS x2 |
| **negative/matrix_depth3_shapes_wrong.c** | **FAIL x2**, class (c): output verbatim: `a front-end diagnostic in a run that reached Silicon (a warning is unexpected output; tests are warning-free): "tests/memory/negative/matrix_depth3_shapes_wrong.c", line 12: warning #550-D: variable "b" was set but never used` and `tests/memory/negative/matrix_depth3_shapes_wrong.c:14: error: out-of-bounds: writes \`b[0][j]` ... whose third index may be outside \`b[0][j]\``. The registered error is `out-of-bounds @ L14`, and that is what is reported. |
Totals: `102 passed, 2 failed, 0 skipped, native-ok runs: clang 20, GCC 20`. The registered analogies (permission at the range calls, lifetime for kept cell/row/matrix, unsupported_type for the three address forms, array_address_null_test for the five row tests, return_local_address with its two warnings, unsequenced_modification for the same cell, uninitialized after a loop that writes other cells) all came out as registered.

## What did not run / not done
- The four question-395 box-runnable files (not re-run, as ordered); the staging pin (edg-backend's `rejections.py` has it; its L25 row and header are left as they are); lint item 1's neighbours; the two-receiver fixture; Task C (items 3 and 4, item 1's residue). None begun. My probes: 0 of 10 used.
- Per-test times (see 4).
- I did not run `check.sh` or anything on the Mac in this turn.

## State
The tree is as in j1 plus nothing: this turn wrote only build/m4.5e1e2e/b2/mutate_j1.py and this report. Context: about 430k tokens used at this report; the state file is up to date and says Task C and the later slices' tests go to a fresh instance if this turn ends past 450k.
