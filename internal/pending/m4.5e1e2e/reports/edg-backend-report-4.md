# edg-backend report 4: the early end-to-end probe of slice 1 (throwaway, lane `edg` only)

2026-12-01. Nothing committed, nothing shipped to `il` or `work`. Lane `edg` is back on a clean ship of edg3 (`refs/tmp/e1e2e-edg3b` = edg3, HEAD 8676519865, `git status --short` empty, built, `kOpenDepth3 {false}` in the lane's tree).

## The composed tree (throwaway)
`refs/tmp/e1e2e-e2e1` = commit 23bf77944e, parent cd6ffb4c: src/backend/encode.cpp from `refs/tmp/e1e2e-edg3` with `kOpenDepth3 {true}` (one-token change, the blob made by `sed`), plus src/vir and src/viper from `refs/tmp/e1e2e-il7` (the latest ref whose state-file table line has (a) to (e): il7, 1c; il8, il9, il10 exist but have no table line and were not taken). `git diff --stat cd6ffb4c e2e1`: encode.cpp, selftest.cpp, selftest_cases28/37/38.inc, check.cpp, lower.cpp. Shipped to lane `edg` as a new name, `box_lane.sh build edg` (51 s), `git status --short` empty before every run.

## 2. Single-file probes (both modes, `build/cerastes verify <file> --keep-vpr`; sources `build/m4.5e1e2e/e2e1/src/`; outputs `build/m4.5e1e2e/edg2/out/{E2E,E2E2}/{c23,cxx20}/`)

Times are wall times on the loaded box (load 80 to 90 from other users): upper bounds. Both modes gave the same outcome for every probe.

| Probe | Expected | Got (exit; message) | Time c23 / c++20 |
|---|---|---|---|
| p01_matrix_depth3 (draft `matrix_depth3.c.txt`: `cube(i,j,l)` symbolic, `corner()`) | verified | **verified** (exit 0) | 6.1 s / 5.3 s |
| p02_matrix_depth3_wrong (draft: `l <= 4`) | out-of-bounds at L13, once | **exit 1, one error: `L13 out-of-bounds: writes c[i][j][l], whose third index may be outside c[i][j]`**; nothing else | 5.6 s / 5.2 s |
| p03_init_zero_fill (`int c[2][2][3] = {{{1}, {2, 3}}, {{4}}}` read back: written cells and the zero-filled ones) | verified | **verified** | 10.2 s / 8.6 s |
| p03w_init_wrong (`CERASTES_CHECK(c[0][0][1] == 1)`, the cell is zero) | error check @ L5 | exit 1, `L5 check: this check may not hold` | 5.7 s / 5.4 s |
| p04_addr (`int *q = &c[i][j][l]; *q = 9;` read back `c[i][j][l] == 9`) | verified | **verified** | 5.4 s / 5.5 s |
| p04w_addr_wrong (`r == 8`) | postcondition error | exit 1, `L9 postcondition` | 5.1 s / 5.2 s |
| p05_row_to_range (`set(c[1][2])` with `owns_range(q, 4)`, `q[2] == 7`, read back `c[1][2][2] == 7`; `c` fully initialized with 24 explicit zeros) | verified | **verified** | **184.8 s** / 151.2 s |
| p05w_row_to_range_wrong (`r == 6`) | postcondition error | exit 1, `L13 postcondition` | 188.0 s / 158.5 s |
| p06_matrix_to_rows (`set(c[1], 3)` to `int a[][4]` with `owns_range(a, n)`, `n == 3`, `a[1][2] == 5`, read back `c[1][1][2] == 5`; 24 explicit zeros) | verified | **verified** | **140.3 s** / 126.7 s |
| p06w_matrix_to_rows_wrong (`r == 4`) | postcondition error | exit 1, `L13 postcondition` | 142.0 s / 137.1 s |
| p07a_oob_first (`c[i][0][0] = 1`, `i <= 2`) | out-of-bounds, first index | exit 1, `L6 out-of-bounds: writes c[i][0][0], whose first index may be outside c` | 5.1 s / 5.2 s |
| p07b_oob_second (`c[0][j][0]`, `j <= 3`) | second index | exit 1, `... whose second index may be outside c[0]` | 5.3 s / 4.6 s |
| p07c_oob_third (`c[0][0][l]`, `l <= 4`) | third index | exit 1, `... whose third index may be outside c[0][0]` | 4.8 s / 5.2 s |
| p08_unwritten (`return c[1][1][1]` after writing `c[0][0][0]`) | uninitialized | exit 1, `L6 uninitialized: c[1][1][1] may be read here before it is given a value` | 4.9 s / 5.0 s |

Not built yet (must stop cleanly; all exit 2, front-end style rejection, 24 to 38 ms, **no exit 3, no "verified"**):

| Probe | Tag, line | Message (start) |
|---|---|---|
| n01_loop (a `while` in a function that holds `int c[2][2][2]`) | `unsupported_expression` L8 (the `while`) | "a loop in a function that holds an array of matrices (decision 0064 item 13, three dimensions: loops over an array of matrices are not built)" |
| n02_shape_ii (`struct W v[2]` with `int m[2][3]`, `v[i].m[j][l]`) | `unsupported_expression` L7, L8, L9 (declaration and accesses) | "variable 'v' is an array of struct W, whose elements hold an array member that is not an array of scalars standing directly in the element (decision 0064 item 2, depth 3 ... slice 4)" (check.cpp's refusal; the encoder lets it through) |
| n03_row_param (`int a[][2][3]` with `owns_range`, `a[i][j][l]`) | `unsupported_expression` L2 (and L3, L4: contract rows) | "'a' is a pointer to int[3][2] (decision 0064 item 13: a pointer to an array is the type of a row parameter and of nothing else)" |
| n04_global_cube (`int g[2][3][4]` at file scope, used in a function) | `unsupported_expression` L2 | "the global 'g' is an array of int[4][3] (decision 0064 item 2: depth 3 ... slice 4)" |
| n05_cube_member (`struct K { int c[2][3][4]; }`) | `unsupported_expression` L2 | "the member 'c' of the struct 'struct K' is an array of int[4][3] ..." |

**Findings: no mismatch, no internal error, no wrong verdict.** One probe of mine was wrong, not the tool: my first p05/p06 passed an unwritten `int c[2][3][4]` to a callee that needs every cell to have a value, and the tool reported `uninitialized: passes &c[1][2][0] to set, whose parameter q needs every element of q[0..4) to have a value` (correct, in both positive and "wrong" versions); fixed by a full 24-zero initializer and re-run (the table's rows).

**One thing to know (test budget).** p05 and p06 take 125 to 190 s here; the other cube probes take 5 to 10 s. The box was at load 80 to 90 so part of it is queuing, but the two probes are the ones with a 24-cell nested initializer followed by a range-permission call; if the test-mutator's must-verify tests for "a row / a matrix as an argument" need a fully initialized cube they will be slow (plan rule: a test over 60 s is listed). Smaller bounds (`int c[2][2][2]`) would be cheaper; I did not measure that.

## 3. Neutrality on the gate-open build (lane `edg`, e2e1)
- `regen_vpr.py`: 7,439 expected, 7,439 written, 0 missing; **`vprdiff.py` against the baseline regeneration: 7,439 identical, 0 differences.** (The brief's one exception, `matrix_reject_slice4_staging.c`, has no Viper: it is a rejected test, so it is not in the regeneration.)
- `rejections.py --base build/m4.5e1e2e/s0/rejected-base.txt`: 2,701 runs, 4,039 lines; **only `matrix_reject_slice4_staging.c` differs, in both modes**: base L20 `unsupported_type` and L25 `unsupported_type` become (nothing at L20: the cube local is accepted now) and two `unsupported_expression` rows at L25 (the row parameter `int a[][2][3]`: the `row3` declaration and its parameter row). Nothing else changed.

## 4. The lint (UNCHANGED committed `scripts/lint_viper.py` from cd6ffb4c, run from a scratch tree `build/m4.5e1e2e/e2e1/lintroot/` made by `git archive cd6ffb4c scripts internal/decisions`, so it finds decision 0028 as it does in the repository)
Kept Viper and maps of all 14 probes (the verifying ones and the failing ones) are in `build/m4.5e1e2e/e2e1/vpr/{c23,cxx20}/` (`pNN_*.vpr` and `.vpr.map`, 28 files per mode). Result for each mode (identical for both): **`lint_viper: 76 problems in 14 files`**, verbatim in `build/m4.5e1e2e/e2e1/lint-c23.txt` and `lint-cxx20.txt`. By kind, as expected (no rule for three bound variables):
- 16 lines `method alloc_arr_mat_int_<R>_<C> is not the trusted array allocation of decision 0059 item 3: (an element that is a structure, decision 0064 items 3 and 6) ensures forallk:Int,j:Int,l:Int::{loc(member(loc(member(loc(block_of(r),k),0),j),0),l)}0<=k&&k<n&&0<=j&&j<3&&0<=l&&l<4==>acc(loc(member(loc(member(loc(block_of(r),k),0),j),0),l).v_int) is not one of the clauses of decision 0064 items 3 and 6`, one per file at the `alloc_arr_mat_*` method line (L29), and 2 `zero_arr_mat_int_2_3` lines (L40: `requires forallk:Int,j:Int,l:Int::{...}... is not one of the clauses of decision 0064 items 3 and 6`) in p03 and p03w;
- 60 lines "`forall` outside the shapes of decision 0059 ... a `acc` row of a `exhale` over `0 <= k && k < 2` of `v_c__<n>`, which ..." at the scope-exit rows (the `exhale`/`assert` rows of the cube local at the end of each function: e.g. p01 L74 L75 L82 L83 L114 L115 L122 L123; p04 L75 L76 L83 L84; p05 L312 L313 L320 ...).
No other kind of line (no inhale/assume, no domain, no termination, no position-map line). So the only gaps are the third bound variable in the trusted allocation/zero-fill clauses and in the scope-exit `exhale`s.

## What did not run
No `run_tests.py`; no new test files in the tree; the VIR self-test of this composed tree was not run (il7's own table has it); `check.sh` not run; shape (ii), loops, row parameter, global and member forms were only checked for their clean rejection (their slices are not built); the unguarded 5-10 s probes were not re-run on a quiet box; p05/p06 not timed with a smaller cube.

## Files
Probe sources `build/m4.5e1e2e/e2e1/src/` (n01..n05, p01..p08 with `w` twins); kept Viper `build/m4.5e1e2e/e2e1/vpr/`; lint output `build/m4.5e1e2e/e2e1/lint-{c23,cxx20}.txt`; the composed throwaway ref `refs/tmp/e1e2e-e2e1` (never joined); proofs in lane `edg` `build/e1e2e-e2e1/` (regen, vprdiff.log, rej.txt/log).
