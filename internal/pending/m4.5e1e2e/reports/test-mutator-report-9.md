# test-mutator report 9 (instance 5): Task G1, the 34 Task F files run once on j2

Nothing committed; no `expect:` line touched; nothing run on the Mac except file copies, reading, and text edits. Lane `work` = `refs/tmp/e1e2e-tm-g1` (base j2 `0bf07db5` + scripts/ and tests/; identical to the predecessor's tm-f1, checked by `git diff refs/tmp/e1e2e-tm-f1 refs/tmp/e1e2e-tm-g1` empty), `git status --short` empty, `git diff --stat HEAD~1 HEAD -- src` empty. After G1 the lane was moved to `refs/tmp/e1e2e-tm-g2a` (same base, scripts/tests only; see section 4).

## LEAD
- NO twin verified and NO positive errored. Every registered error appears at the registered line, with the registered category, in both modes; every positive verifies.
- 30 of the 34 files PASS (both modes, and the 13 positives' native-ok runs with clang and GCC).
- 4 files FAIL, all class (c), test-side, and all for ONE reason: front-end `warning #550-D: variable "v" was set but never used` ("a warning is unexpected output; tests are warning-free"). The verdict inside each failing run is the registered one. No expect line was changed; the fix proposals are below (to apply when you say).

## 1. The table (one invocation per file: `run_tests.py -v -j 2 <file>`, serial, one holder)
Times are wall seconds of the whole invocation, which includes about 12 to 15 s of fixed start-up (the four native-ok canaries) and the box's load (load average 160 at one point, 13 to 30 otherwise): upper bounds. Both modes in every row: c23 and c++20 give the same result in every file; "ok" = verified/error as registered in both modes.

| file | result (c23, c++20) | time |
|---|---|---|
| matrix_depth3_member.c | PASS, PASS (+4 native-ok) | 16.1 |
| matrix_depth3_member_rw.c | PASS | 19.6 |
| matrix_depth3_member_init.c | PASS | 21.3 (ran under the first, parallel attempt; see section 3) |
| matrix_depth3_member_members.c | PASS | 21.1 |
| matrix_depth3_member_address.c | PASS | 17.4 |
| matrix_depth3_member_pointer.c | PASS | 60.7 |
| matrix_depth3_member_pointer_cell.c | PASS | 21.6 |
| matrix_depth3_member_row_pass.c | PASS | 43.3 |
| matrix_depth3_member_matrix_pass.c | PASS | 41.7 |
| matrix_depth3_member_loop.c | PASS | 45.8 |
| matrix_depth3_member_sequencing.c | FAIL both modes (warning #550, class c) | 17.4 |
| matrix_depth3_member_cells.c | PASS | 22.6 |
| matrix_depth3_member_through_pointer.c | PASS | 35.5 |
| negative/matrix_depth3_member_wrong.c | PASS (out-of-bounds @ L17) | 16.3 |
| negative/..._rw_wrong.c | PASS (postcondition @ L20, L29) | 17.1 |
| negative/..._index_high.c | PASS (out-of-bounds @ L19, L27, L35) | 16.4 |
| negative/..._unwritten.c | PASS (uninitialized @ L17) | 16.2 |
| negative/..._init_wrong.c | PASS (check @ L17, L24) | 24.7 |
| negative/..._members_wrong.c | PASS (postcondition @ L33, L44, L54) | 22.7 |
| negative/..._address_wrong.c | PASS | 16.9 |
| negative/..._lifetime.c | PASS (permission @ L21, lifetime @ L31) | 16.9 |
| negative/..._pointer_wrong.c | PASS | 57.8 |
| negative/..._row_pass_wrong.c | PASS | 39.0 |
| negative/..._matrix_pass_wrong.c | PASS | 38.4 |
| negative/..._loop_invariant_entry.c | PASS (invariant-entry @ L20) | **126.6** (over 120 s) |
| negative/..._loop_invariant_preserved.c | PASS | 47.1 |
| negative/..._loop_unwritten.c | PASS | 21.6 |
| negative/..._loop_index_high.c | FAIL both modes (warning #550, class c) | 29.8 |
| negative/..._sequencing_unsequenced.c | FAIL both modes (warning #550, class c) | 17.0 |
| negative/..._cells_wrong.c | FAIL both modes (warning #550, class c) | 18.4 |
| negative/..._through_pointer_wrong.c | PASS | 33.7 |
| negative/..._unatomed.c | PASS (the two-errors-per-line lines as registered) | 20.0 |
| negative/..._whole_values_reject.c | PASS (six `rejected` lines) | 1.8 |
| negative/matrix_depth3_loop_reach_false_alarm.c | PASS (the pinned false alarm, check @ L27) | 26.4 |

(The 34 rows are the 13 positives, the 20 twins and pins, and the false-alarm pin.)

Over 60 s: `matrix_depth3_member_pointer.c` 60.7 s and `negative/matrix_depth3_member_loop_invariant_entry.c` 126.6 s. The second was run while the box's load average was 160 (04:56 to 04:58 UTC; the next run, `_invariant_preserved.c`, a sibling with the same loop, took 47 s at load 30), so 126.6 s is mostly load; I would shrink nothing before a rerun on a quiet box (what I would shrink if it stays over 120 s: the second element's `{0, {{0, 0}, {0, 0}}}` initializer to a zero fill `= {}`, which cuts the init rows of the entry check). Not restructured.

## 2. The four failures, classified (class (c), nothing else)
For each, the run reached Silicon, the verdict was the registered one, and the harness refused the file for an unexpected warning:
1. `tests/memory/matrix_depth3_member_sequencing.c` (the POSITIVE): output `verified`, then `line 17: warning #550-D: variable "v" was set but never used  struct W v[2];`. The program only writes `v` and reads nothing.
2. `negative/matrix_depth3_member_sequencing_unsequenced.c`: output `error: unsequenced: modifies m[0][j] and accesses m[0][0] ... ` at L17 (as registered), then warning #550 at line 16 for `v`.
3. `negative/matrix_depth3_member_cells_wrong.c`: output `L16: error: check` and `L27: error: postcondition` (both as registered), then warning #550 at line 14 (`struct WB v[2] = {};`, whose cells are read only in a `CERASTES_CHECK`, a no-op natively).
4. `negative/matrix_depth3_member_loop_index_high.c`: output `L20: error: out-of-bounds: writes m[1][i + 1], whose second index may be outside m[1]` (as registered), then warning #550 at line 15 (`struct W v[2] = {{0, ...}}`, only written).
Proposed fixes, to be applied only on your word (each keeps its expect lines; a read of `v` that the native compile sees): (1) and (2) read a cell in the return (`return x + v[i].m[0][0] * 0;` is warning-free but ugly: prefer `return x + v[i].m[0][0] - 1;` in (1), where the cell holds 1, and the same shape in (2)); (3) read the cells in the returns (`return v[1].m[0][2] ? 1 : 0;` and `return x + 0 * ...`: see the pattern of `_cells.c`, which passes); (4) `return i + v[0].m[0][0];`. These are program-only changes in a never-committed file, class (c).

## 3. Process notes (nothing hidden)
- My first launch ran the files four at a time and failed: run_tests.py holds `build/vpr.lock` ("another run_tests.py is using build/vpr"), rc 2 in 1.4 s for 32 files. Only `_member_init.c` and `_whole_values_reject.c` ran in that attempt (rc 0, the first got the lock, the second needs no Silicon); the other 32 were run serially afterwards. No file ran twice with a result; the first attempt's output is `build/e1e2e-g1/times-parallel-attempt.txt` in the lane.
- Per-file output: lane `build/e1e2e-g1/<path with / as _>.out`; the driver script `build/m4.5e1e2e/g1/one.sh` (also in the lane), the table `build/m4.5e1e2e/g1/table.txt`.

## 4. The lint (G1's second half), on the shipped lint (tm-g1's scripts = j2's)
| corpus | result |
|---|---|
| the 34 files' Viper (regen_vpr.py `--only`: 66 files, 33 verified/error tests x 2 modes; the pin is `rejected`, no Viper) | `lint_viper: 66 files clean` |
| j2's regeneration (build/e1e2e-j2/regen, 7,511 files) | `lint_viper: 7511 files clean` |
| j2's VIR self-test output (build/e1e2e-j2/vir, 3,498 files) | `lint_viper: 3498 files clean` |
| `scripts/test_lint_viper.py` | 1,405 tests, OK (75.5 s) |
All three lints exit 0. Lists: lane `build/e1e2e-g1/lint-*.txt`, `test_lint_viper.out`.

## 5. G2 interim (written, partly measured; report 10 will be the full account)
- `scripts/lint_viper.py`: the refusal "an element with more than one matrix member" in `aggregate_array_problem` is REMOVED (the check `nested_lens != matrix_leaves`, member by member, stays; roles, leaf keys and counts are per member already). Not an amount, guard or kept-flag site. The unchanged shipped lint refuses all of the following; the edited lint accepts them: the audit's `a_init.c.c23.vpr` (`{n, a[6], m[2][3]}`, `{m[2][3], n}`, `{n, m1[2][3], m2[2][3]}`) and `c_inv_wmat_3.c.c23.vpr` (`{n, m1[2][3], m2[3][2]}` with loops): "2 files clean"; and three fresh REAL fixtures from j2's own `cerastes verify --keep-vpr` of small accepted programs (all three verify), now in `scripts/testdata/part_e/real_two_{init,loop,mid}.vpr(.map)`: `W2{n,m1[2][3],m2[2][3]}` with an initializer, `W2{n,m1[2][3],m2[3][2]}` with a zero fill and a loop keeping cells of both, `WM2{m1[2][3],k,m2[3][2]}`.
- `scripts/test_lint_viper.py`: the old pin `test_an_element_with_two_matrix_members_is_refused_until_there_is_text_of_it` (a hand-made two-matrix text pinned as refused) pins a refusal of a shape that is now admitted, so it is REMOVED (it would have failed with the rule); the new class `PartETwoMatrixTests` (15 tests) replaces it. Its twins: one matrix's rows at the other's member index (alloc, zero fill, one row and every row); both traded; one matrix's rows with the other's counts (m1[2][3] against m2[3][2]) in alloc, zero fill, exits and loop rows; each matrix's nested length fact missing, about the wrong member, with the other's counts, off by one; the outer lengths; the zero fill without a matrix's leaf; the scope exit's rows; the loop's kept rows at the other index and counts and over a member the allocation lacks; the local structure's `alloc_struct_*` rows with the other's columns.
- Run once in the lane (snapshot `refs/tmp/e1e2e-tm-g2a`): 15 tests, 14 passed, 1 failed on the test's own count (it expected 3 kept rows per member, there are 2: kept flag, kept value). Fixed since in the worktree (not yet re-run). No twin failed to be refused.
- NOT done yet: weakening checks of the new rule; the full `test_lint_viper.py` and the whole-regeneration and self-test lint with the edited lint (set-diff vs the shipped lint, NEW lines must be empty); `py_compile`; G3 (not started: only the text of `il-real-text/e1e2f_mprange_*` read).

## 6. Files (all in the worktree, uncommitted)
Edited: `scripts/lint_viper.py` (one block), `scripts/test_lint_viper.py` (one test removed, class `PartETwoMatrixTests` added before `TrustedClauseGroupingTests`). New: `scripts/testdata/part_e/real_two_{init,loop,mid}.vpr(.map)`. Scratch: `build/m4.5e1e2e/g2/` (audit copies, the three C sources `src/g2_two_*.c`; the sources are not tests and are not in the tree), `build/m4.5e1e2e/g1/` (one.sh, lint1.sh, table.txt). Lane: `build/e1e2e-g1/`, `build/e1e2e-g2/` (a lint copy `x/` with symlinks, the audit text, the three programs). State file: `build/m4.5e1e2e/test-mutator-state.md`.
