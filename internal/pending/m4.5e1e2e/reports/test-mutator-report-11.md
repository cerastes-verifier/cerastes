# test-mutator report 11 (instance 6): Task G4, slice 2's C-level tests, the pins of what stays rejected at three dimensions, the staging pin retired

2026-12-01. Lane `il` (the coordinator's change: lane `il`, base refs/tmp/e1e2e-j5 = 696e2b0f, GO). Nothing committed. Snapshots (base j5, `scripts tests`): refs/tmp/e1e2e-tm-g4a (first run), -g4b (after the class (a)/(c) corrections), **-g4c (final: the tree as it stands)**. In the lane after each ship: `git status --short` empty, `git diff --stat HEAD~1 HEAD -- src` empty (HEAD~1 = 696e2b0f). Load 16 to 22 throughout; times are upper bounds. Task H not started (context and time): listed under "Not done".

## Result in one paragraph
32 new files: 13 positives, 14 twins and 5 pin files, all passing in both modes on j5 after four corrections (none a twin that verifies; none a positive that errors). The staging pin is deleted in the tree. `run_tests.py --check-headers`: 6818 of 6818 headers ok. `test_lint_viper.py`: 1438 tests OK. The lint (tm-l3a's) over j5's regeneration (7,577 files), over the 54 Viper files of the new tests and over j5's self-test output (3,631 lowering cases written, 586 rejection cases, 0 problems, written by me into build/e1e2e-g4/vir; **including the 13 `e1e2f_mrows_*` cases**): **0 problem lines each**. A refusing control (one `alloc_arr_mat` ensures weakened in a copy of a regenerated file) draws 17 problem lines, so the sharded lint does read these files.

## The files, each expectation and its source
Header rule used everywhere: `Pre-registered from record 0064 ...` (item 13 "Three dimensions" and the paragraph "As built in the continuation's fourth session", with the item named in each file) AND the measured output of the A3 probe named (both modes, snapshot c260a8b0); every row is at the function's marked `// <- here` line, categories only (no message is quoted). Only functions that drew exactly ONE row in A3's run were taken (advisor), except where said. Every positive has `native-ok`. Generators (never rerun, files are in the tree): build/m4.5e1e2e/g4/gen_g4.py + lib.py (output copy g4/out/), gen_pins.py (g4/out_pins/). Times are first-run seconds, both modes (`run_tests.py` on the one file); the second figure is the final run where a file was corrected.

| Positive (tests/memory/) | Twin (tests/memory/negative/) | Rows of the twin (category x count) | Source | Time pos / twin |
|---|---|---|---|---|
| array_rows_param_depth3.c | array_rows_param_depth3_wrong.c | postcondition @ L14 | the draft pair, copied verbatim (e2e3 bp3 / c01w measured: verifies; postcondition at L14) | 36 / 21 |
| ..._sequencing.c (9 `ok_`) | ..._sequencing_wrong.c (21 `bad_`) | 21 x unsequenced | A3 s1/s1a_calls.c + s1b_calls2.c; **the five rows of finding 2** (bad_wm_wr, bad_wr_wm, bad_wm_wr0, bad_wm_rr, bad_rm_wr) are in it, with ok_wm1_wr_c1 and ok_rm_rr | 35 / 41 |
| ..._pairing.c (8 `ok_`) | ..._pairing_rows_wrong.c (7) ; ..._pairing_matrices_wrong.c (4) | 6 x permission + 1 postcondition ; 3 x permission + 1 check | A3 p1/p1b_rows_matrices.c split in three (it took 62 s as one file); finding 2's `g_mr(c, 2, c[1], 2)` and siblings; `g_mr(c, 1, c[1], 2)` verifies (ok_mr) | 51 / 39 ; 98 |
| ..._trio.c (3) | ..._trio_wrong.c (4) | 3 x permission + 1 unsequenced | A3 z1/z03_trio.c | 49 / 49 |
| ..._pairing_cell.c (4) | ..._pairing_cell_wrong.c (10) | 9 x permission + 1 postcondition | A3 p1/p1a_cell_scalar.c (alias traps with a cell and with a range of scalars) | 34 / 37 |
| ..._spellings.c (8) | ..._spellings_wrong.c (3) | postcondition, 2 x out-of-bounds | A3 f1/f06_spell_calls.c + c2/c2a_spell.c (the six spellings, called and forwarded) | 47 (46 final) / 37 |
| ..._bounds.c (2) | ..._bounds_wrong.c (9 functions, 12 rows) | 8 x out-of-bounds + 1 permission + `bad_first_high`'s 3 out-of-bounds + 1 permission | A3 c2/c2b_bounds.c singles + e2e3 c03a for the first index | 24 / 21 |
| ..._calls.c (6) | ..._calls_wrong.c (13) | permission x5, precondition, uninitialized x2, postcondition x5 (incl. bad_return_more), check | A3 c2/c2c_calls.c (counts, forwarding, a declaration without body) | 29 / 33 |
| ..._frame.c (2) | ..._frame_wrong.c (13) | 13 x permission | A3 w1/w1c_frame.c | 27 (23 final) / 33 |
| ..._tie.c (2) | ..._tie_wrong.c (8) | 8 x division-by-zero | A3 w2/w2a_tie.c (the tie under reads_range, absent under owns_range) | 23 (20 final) / 32 |
| ..._fill.c (1) | ..._fill_wrong.c (6) | out-of-bounds x2, permission, check x2, postcondition | A3 l1/l1a_fill.c | 26 / 27 |
| ..._inv.c (3) | ..._inv_wrong.c (7) | invariant-preserved x2, invariant-entry x3, permission, termination | A3 l1/l1b_inv.c | 30 / 35 |
| ..._distinct_bounds.c (1) | ..._distinct_bounds_wrong.c (8) | check x3, postcondition, precondition x3, permission | A3 x1/x16_distinct_bounds.c | 26 / 27 |

All names are `array_rows_param_depth3_<topic>[...].c`. A twin's `twin:` line is its positive (the two pairing twins name `..._pairing.c`).

### The pins (tests/memory/negative/, one function per form, `rejected` rows; none from the record alone)
All tags are MEASURED: the closed positions' from edg-backend report 10 Part B (probes bn2 to bn10, snapshot edg4); the forms on a row parameter from A3's n1 probes (the row parameter's position is open in A3's tree as in j5). The combined files were not measured as combined; they passed at their registered lines.
- `array_rows_param_depth3_reject_declarations.c` (twin matrix_depth3.c): global cube, the same through a typedef (unsupported_type), `static` local cube (unsupported_type), a cube member and a member array of structures with a matrix member (unsupported_declaration). 5 rows.
- `array_rows_param_depth3_reject_literal.c` (C only, `// c-only:`): a three-dimensional array compound literal, unsupported_type. See correction 1.
- `array_rows_param_depth3_reject_struct_elements.c` (twin matrix_depth3_member.c): a global `struct W gv[2]` and a `static` local `struct W v[2]` (declaration unsupported_type, then two unsupported_expression uses each) and a range over structures with a matrix member (owns_range: unsupported_annotation, then two unsupported_expression). 9 rows.
- `array_rows_param_depth3_reject_forms.c` (twin array_rows_param_depth3.c): an `owns_range` under a guard in the requires and in the ensures (question 397; 2 x unsupported_annotation), `must_init`, `ref_to_uninit`, `owning(n)` on the row parameter (unsupported_annotation each), the address of a matrix `&a[1]` and of a row `&a[0][1]` passed on (unsupported_type each). 7 rows.
- `array_rows_param_depth3_reject_pure.c`: a `pure` function with a row parameter, `cerastes-pure_function` (kept apart: its channel is the pure-function reader's).
The Pins lines say the forms are not built and name no session. Forms I did not pin because the existing tests already cover them at this depth: the address of a local cube's matrix and row (matrix_depth3_reject_address.c), null/truth tests (matrix_depth3_reject_null_test.c), whole structure values (matrix_depth3_member_whole_values_reject.c). Not pinned and not in my sources: `restrict`/`const` on the parameter, a matrix of structures, a pointer to a matrix as a local, compare/null test/assignment of the parameter (A3 n1 m14 to m16; only the encoder's rows exist: each is `unsupported_expression`), `owns_block` beside a range over matrices (il-analyst table row 19: no check.cpp pin).

### The staging pin
`tests/memory/negative/matrix_reject_slice4_staging.c` is deleted in the working tree (not `git rm`). Its name occurs in no other file but a Pins-line mention in tests/memory/negative/array_reject_matrix_forms.c (history prose, not a reference to the file); its twin `tests/memory/matrix_local.c` keeps other twins. tests/README.md does not name it, so nothing to edit there.

## The run (lane il, j5, serial, `run_tests.py` per file, both modes)
First run on tm-g4a: 31 files (the literal file did not exist yet); **26 passed at once, 5 failed**. All five are classified below; every one was corrected and re-run to a pass (g4b, g4c). The final state is 32 files, 32 pass. No file over 120 s. Over 60 s, listed: `..._pairing_matrices_wrong.c` 98 s (it holds the five-call `bad_vacuity_pairs`, the named departure from the one-call-per-function rule; the probe's file took 62 s as one file). Slowest of the others 51 s (`..._pairing.c`).

### Failures, each classified
1. **(a) `reject_declarations.c`, c++20 only**: the three-dimensional array compound literal at L67 gives `unsupported_expression` ("an array compound literal in C++ ... decision 0063 item 12"), not `unsupported_type`; c23 passed. The e2e3 probe bn10 was measured in C. Correction (a new test, listed): the literal moved to its own C-only file (`reject_literal.c`, with the `c-only:` line the harness requires: it first failed its header check, then passed); the declarations file lost that row. The tag in c23 is the measured one. The C++ row is the older array-compound-literal rule, not a depth-3 rule.
2. **(a) `bounds_wrong.c`, both modes**: `bad_first_high` (the e2e3 c03a function, `a[i][j][l]` with `i <= n`) draws FOUR rows at its line, the first-index out-of-bounds, the second and the third out-of-bounds and the permission to write, the same four as A3's c2b `bad_first_high`; edg-backend's report quoted only the first. The designed error is at the designed line and it is the first; the others are consequences (the cell cannot be found). Correction: three more `expect` lines, which shifts every row of that file by 3 (header recomputed, the Pins line's list updated). Not a twin that verifies.
3. **(c) `frame.c`, `tie.c`: native-ok** (clang `-Wunused-parameter`): the verify result passed in both modes. Fix: `[[maybe_unused]]` on the unread parameters (the form the depth-2 tests use). `(void)a;` is NOT used (a row parameter used as a value is a rejected form).
4. **(c) `spellings.c`: native-ok, GCC only** (`-Wstringop-overflow`): `s2(int a[5][2][3], ...)` called with a cube of 2. Fix: `ok_call_all`'s cube is `int c[5][2][3]` in the positive (the call counts stay 2); ADAPTED, not measured in that form (46 s, passes). The twin keeps the measured `int c[2][2][3]`.
No failure was a twin that verified or a positive that errored. A3's list of its own wrong expectations (`ok_call_all` unsequenced in c2a; `ok_forward_fewer` overflow; the `g_*_rr` helpers' sums; `x01`, `x04`, ...) was not taken.

## Adaptations and departures (the audit trail)
- ADAPTED, not measured in that form: the helpers `g_mr_rr`, `g_mm_rr` and `g_mc_rr` (they sum two cells and drew `overflow` rows in A3's probe in every file) bound the cells they sum in their `requires`; the headers of pairing.c, pairing_rows_wrong.c and pairing_cell*.c say so. They passed at the registered rows.
- `bad_first_high` of bounds_wrong.c is e2e3's c03a over `int a[][2][2]` while the rest of the file is `[2][3]` (as measured); its row count is correction 2.
- One-call-per-function rule: named departures `ok_call_all` (six calls, spellings.c) and `bad_vacuity_pairs` (five, pairing_matrices_wrong.c, 98 s). The other files with several calls pass small cubes (`[2][2][3]`, `[2][3][4]`).
- A multi-row function was taken only in bounds_wrong.c (after correction 2).

## What was NOT turned into tests (rows of A3's last table, and what I dropped from the ones I took)
Rows not taken (cap 30 reached): `ghosts per cell` (w1/w1b_clause.c, 11 division-by-zero twins), `cerastes_old`/`decreases` (w1d), `counts of zero and below` (y04, q2a), `pairing through a forwarder; two reads` (p1c), `pairing at a return` (p1d), `amounts` (z02), `loops: an index outside in an invariant` (l2c, to be split, 68 s), `loops: callees, other ranges, forms` (l1d, l2e, f01), `sequencing: a call beside an access; forwarded` (s1c, s1d, f07), `sequenced forms and statements` (s1e, q07, x13), `cell types` (x08a bool cells), `beside other atoms` (x03, x05, x02), `C++` (z06), `distinct bounds`' sibling x17 (bounds of 1), the six-spelling twin `bad_s2_outer_is_no_promise` (4 rows), A3's `bad_forward_past` (3 rows: one an overflow), `bad_fill_first` (5 rows), `bad_first_neg`, `bad_no_atom_read/write` (2 rows each), `bad_one_past_first`, `bad_one_past_second` and `ok_one_past_last` (warning #550 in C++ beside `(void)q`), `ok_forward_fewer`, `ok_cube_uninit_to_owns_fails_too` (a misnamed file function with no twin value), A3's n1 refusals other than those pinned above. The advisor's rule applied: only single-row functions.

## Proofs run (lane il, j5 + my tree)
- `python3 scripts/run_tests.py --check-headers`: 6818 of 6818 headers ok, 0 orphan golden files, 1 skipped.
- `python3 scripts/test_lint_viper.py`: Ran 1438 tests, OK (111 s).
- Self-test written by me: `build/cerastes-vir-selftest build/e1e2e-g4/vir`: 3631 lowering cases, 586 rejection cases, 0 problems. Lint of those 3631 files (glob form, 48 shards): 0 problem lines, including the 13 `e1e2f_mrows_*` cases.
- Regeneration of the new tests (`regen_vpr.py --only`, 54 files expected, 54 written, 0 missing): lint 0 problem lines. j5's regeneration by the encoder owner (build/e1e2e-j5/regen, 7,577 files): lint 0 problem lines. The lint script is the one in the tree (tm-l3a's), unchanged by this task.
- Scratch: lane il build/e1e2e-g4/ ({one.sh, times*.txt, out/*.out, regen/, vir/, lint-*.txt, lintdir.sh, mut/}); not committed.

## Not done
- Task H (the two-table battery with tm-l3a's lint; L3 finding 4's raw-text tightenings): not started, so nothing to report; the state file says where it stands (it is lane `work` work).
- Mac-side `native-ok`: the lane's run does it with clang and GCC (the canary rows passed); the Mac's Apple clang was not run (not required by the briefing).
- tests/README.md: no sentence added for the 32 new files (the paragraph on the `memory/` area lists no per-file names for e1e2e; the orchestrator may want one line).
- A full `run_tests.py` over tests/ and `check.sh`: not run (not in the budget).

## Questions for the orchestrator
1. The corrections to new tests (class (a): the literal file split and its `c-only:` line, the three extra rows of `bad_first_high`) change `expect` lines of files that never passed before; per the rule they are listed here for your review. Neither touches an existing test.
2. Should the 98 s file (`pairing_matrices_wrong.c`) be shrunk (`bad_vacuity_pairs` to two calls)? It is under the 120 s limit at load 17 to 22; I left it.
