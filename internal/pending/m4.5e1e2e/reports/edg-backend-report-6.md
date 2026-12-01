# edg-backend report 6: the second end-to-end probe, e2e2 (throwaway, lane `edg` only)

2026-12-01. Nothing committed; no worktree file edited (only build/m4.5e1e2e/ files). Lane `edg` is back on a clean ship of edg3 (see the end).

## FIRST: the findings that matter
1. **No probe verified where it must fail, and no probe ended in an internal error.** The one exit status 3 of the run is a Silicon timeout, fail closed (below).
2. **Exit 3 (Silicon timeout, 300 s default `--timeout`): `*p = t; ... u = *p;` through a pointer into a shape (ii) element** (`w7_through_ptr` and its wrong twin `w7w_through_ptr_wrong`, both modes): "cerastes: error: Silicon did not finish within 300 seconds (--timeout)", rc 3 at 300 s, on a box at load 16 to 24. With `--timeout=1200` (c23 only): `w7_through_ptr` **verifies in 532 s**, `w7w_through_ptr_wrong` **fails with `L17 postcondition` in 541 s**. So the encoder's output is right on both; the cost is the problem. Variants (c23 / c++20): `*p = t; return p->m[1][1];` verifies in 89 / 95 s (wrong twin: postcondition, 96 / 95 s); `*p = t; return v[i].m[1][1];` verifies in 92 / 93 s; the same full body with a constant `p = &v[1]` verifies in 126 / 123 s (wrong twin: postcondition, 127 / 133 s); `struct W t = *p;` alone after `v[i].m[0][1] = 6` verifies in 29.5 / 30 s; a plain local `u = t` (no array of structures) verifies in 15 s. Sources: build/m4.5e1e2e/e2e2/src/w7*.c, src3/x7*.c; kept Viper of w7: build/m4.5e1e2e/e2e2/out/c23/w7_through_ptr.vpr. Test-budget consequence: a test of the whole-struct store through a pointer into `v` is a long-test candidate (over 500 s on a loaded box); `*p = t` alone is about 90 s.
3. The test-mutator's draft pair behaves as drafted (d01 verifies; d01w gives exactly one error at L17). The message words for the member shape differ from the cube's (below).

## 1. The composed tree
`refs/tmp/e1e2e-e2e2` = 1fa27e88c4 (parent d9d0ae64 = j1): the tree of refs/tmp/e1e2e-j1 with src/vir and src/viper replaced by refs/tmp/e1e2e-il47's, made with a temporary index (`git read-tree`, `git rm --cached -r src/vir src/viper`, `git ls-tree -r il47 ... | git update-index --index-info`, `write-tree`, `commit-tree`). Checks: `git diff --stat e2e2 il47 -- src/vir src/viper` empty; `git diff --stat e2e2 edg3 -- src/backend` = `encode.cpp | 2 +-` (the gate line); against j1 only src/vir, src/viper differ (5 files). Shipped to lane `edg` (HEAD 1fa27e88c4, `git status --short` empty), `box_lane.sh build edg` rc 0, 48 s.

## 2. Single-file probes (`build/cerastes verify <file> --std=<mode> --keep-vpr=...`, lane `edg`, 6 in parallel; times are wall times on a box at load 16 to 24, upper bounds, outside the test budget)
Sources build/m4.5e1e2e/e2e2/src/ (70 probes, generator mk.py, MANIFEST.txt), src2/ (round 2: 11 refinements, mk2.py), src3/ (round 3: 6 for the w7 timeout). Outputs: out/, out2/, out3/ (each `<mode>/<name>.txt` and kept `.vpr`/`.map`). Both modes gave the same outcome for every probe; times are `c23/c++20`; "rc 1" = one verification error; the message is the first line.

| Probe | Expected | Got (both modes) | Time |
|---|---|---|---|
| d01_member (draft) | verified | verified | 7/7 s |
| d01w_member_wrong (draft) | out-of-bounds at L17, once | rc 1, **one** error: `L17 out-of-bounds: writes m[j][l], whose second index may be outside m[j]` | 7/7 s |
| s01_rw `v[i].m[j][l] = 5; return v[i].m[j][l]` | verified | verified | 8/7 s |
| s01w_rw_wrong | postcondition | `L13 postcondition` | 8/8 s |
| s02a_oob_first (i <= 2) | oob, first index | `L12 out-of-bounds: reads v[i], whose index may be outside v` | 8/8 s |
| s02b_oob_second (j <= 2) | oob, second | `L12 ... writes m[j][l], whose first index may be outside v[i].m` | 8/8 s |
| s02c_oob_third (l <= 2) | oob, third | `L12 ... writes m[j][l], whose second index may be outside m[j]` | 9/8 s |
| s03_unwritten | uninitialized | `L11 uninitialized: m[1][1] may be read here before it is given a value` | 8/8 s |
| s04_init (`{{1,{{2,3},{4,5}}},{6}}`, cells and zero fill checked) | verified | verified | 10/10 s |
| s04w_init_wrong (`v[0].m[0][0] == 3`) | check error | `L10 check` | 11/10 s |
| s04x_zero_fill_wrong (`v[1].m[1][1] == 1`) | check error | `L10 check` | 11/11 s |
| s05_first_member (`struct WF { int m[2][2]; int n; }`) / s05w | verified / postcondition | verified / `L14 postcondition` | 9/8, 9/8 s |
| s06_middle_member (`{int a; int m[2][2]; int b;}`) / s06w | verified / postcondition | verified / `L16 postcondition` | 10/10, 11/10 s |
| s07_array_beside (`v[i].a[j]` and `v[i].m[k][l]`) / s07w | verified / postcondition | verified / `L14 postcondition` | 9/8, 7/7 s |
| s08_address (`int *q = &v[i].m[j][l]; *q = 9;`) / s08w | verified / postcondition | verified / `L15 postcondition` | 7/7, 6/6 s |
| s09_row_to_range (`set(v[i].m[j])`, `owns_range(q, 2)`) / s09w | verified / postcondition | verified / `L20 postcondition` | 22/21, 23/21 s |
| s10_matrix_to_rows (`set(v[i].m, 2)` to `int a[][2]`) / s10w | verified / postcondition | verified / `L20 postcondition` | 25/21, 25/21 s |
| s11_ptr_elem (`struct W* p = &v[i]; p->m[j][l]`) / s11w | verified / postcondition | verified / `L14 postcondition` | 8/8, 9/9 s |
| s11b_ptr_callee_owns (`bump(&v[i])` with `owns(*p)`) / s11bw | verified / postcondition | verified / `L20 postcondition` | 31/29, 33/30 s |
| s12_loop_write (loop over v writing `v[i].m[1][0]`) | verified | verified | 17/16 s |
| s12a_loop_oob_third (`v[i].m[1][2]` constant) | oob | **my probe error**: EDG's `#175-D subscript out of range` at L14, exit 2 (the front end folds the constant) | 0 s |
| r12a_loop_oob_third_sym (`v[i].m[1][i + 1]`) | oob, third | `L14 out-of-bounds: writes m[1][i + 1], whose second index may be outside m[1]` | 15/15 s |
| s12b_loop_unwritten (read of a cell the loop did not write) | uninitialized | `L17 uninitialized: m[0][0] ...` | 11/11 s |
| s13_seq_distinct (`(v[i].m[0][0] = 1) + (v[i].m[1][1] = 2)`) | verified | verified | 8/8 s |
| s13w_seq_unknown (`... + (v[i].m[0][j] = 2)`) | unsequenced | `L11 unsequenced: modifies m[0][j] and accesses m[0][0] ..., and they may be one object` | 8/8 s |
| s13x_seq_same (`(v[i].m[0][0] = 1) + (v[i].m[0][0] = 2)`) | unsequenced | front-end rejection, exit 2: `L11 error #cerastes-unsequenced_modification` | 0 s |
| i1c_kept (cube; invariant `c[0][1][1] == 7`, loop writes `c[1][0][i]`; value used after) | verified | verified | 10/10 s |
| i1cw_wrong_value (invariant `== 8`) | invariant error | `L10 invariant-entry` | 9/10 s |
| i1cx_written_cell (loop writes the cell, invariant `== 7`) | invariant error | `L10 invariant-preserved` | 10/11 s |
| i1cm_measure_cell (`decreases(c[0][1][1] - i)`, invariant `cell == 2`) | verified | verified | 12/12 s |
| i1cy/i1cz/i1cmw (round 1: my `return cell - 5` / `cell - i` with an unknown cell) | postcondition / termination | `overflow: signed int subtraction` (the first error is the subtraction on an unknown value, not the one I meant); redone in round 2 | 9 to 12 s |
| r1cy_written_not_kept (no invariant, loop writes the cell, `return cell`, `r == 7`) | postcondition | `L15 postcondition` | 8/8 s |
| r1cz_other_write_no_inv (no invariant, loop writes another cell) | postcondition if values are not carried | `L15 postcondition`: **an untouched cell's value is not carried through a loop that writes the cube unless an invariant states it** | 8/8 s |
| r1ck_kept_returned (invariant `== 7`, `return cell`, `r == 7`) | verified | verified | 10/9 s |
| r1cmw_measure_range_only (invariant `0 <= cell <= 2`, `decreases(cell - i)`) | I expected an error | **verified**, and rightly: record 0013 item 2 lets the measure be negative at the start of the last iteration; not a finding | 12/10 s |
| r1cmw_measure_no_inv (no invariant on the cell) | error | `L10 overflow: signed int subtraction` | 12/12 s |
| i1v_kept, i1vw, i1vx, i1vm, r1vy, r1vz, r1vk, r1vmw_range_only, r1vmw_no_inv, i1v* round 1 | the same nine rows for `struct W v[2]`, `v[0].m[1][1]` | **identical outcomes to the cube's, row for row** (kept verifies 18 s; wrong value `invariant-entry` 81/74 s; written cell `invariant-preserved` 24/21 s; measure cell verifies 24/22 s; not kept and other-write: `postcondition` 13/12 s and 12/12 s; measure without invariant `overflow` 43/39 s) | 12 to 81 s |
| t1_bool / t1w (cube of `bool`) | verified / postcondition | verified / `L9 postcondition` | 8/7, 8/8 s |
| t2_enum / t2w (cube of an enumeration) | verified / postcondition | verified / `L10 postcondition` | 8/8, 7/8 s |
| t3_ptr / t3w (cube of `int*`) | verified / postcondition | verified / `L10 postcondition` | 8/7, 7/7 s |
| t4_member_ptr / t4w (`int* m[2][2]` member) | verified / postcondition | verified / `L14 postcondition` | 8/8, 8/8 s |
| w1 `t = v[i]`, w2 `v[i] = t`, w3 `v[i] = v[j]`, w4 `take(v[i])`, w5 `return v[i];`, w6 `struct W t = v[i];` | rejected at the C line | all six **rejected at their line** (L12, L12, L11, L16, L11, L11), exit 2, `cerastes-unsupported_type`: "type "a structure read or written as a whole (a copy, `v[i] = v[j]`, ...) when a leaf path through it, counted from the root object of its place, has three index steps ...: not built, the planning that follows the three-dimension step takes it; copy the cells one by one instead (decision 0064 item 13, "Three dimensions", question 396)" is not supported ..." | 0 s |
| w7r_through_ptr_read (`v[i].m[0][1] = 6; t = *p; return t.m[0][1]`) | verified | verified | 29.5/30 s |
| w7_through_ptr (`*p = t; u = *p;`, p = &v[i]) | verified | **exit 3: Silicon timeout at 300 s**; `--timeout=1200`: verified in 532 s (c23) | 300+ s |
| w7w_through_ptr_wrong | postcondition | **exit 3, same**; `--timeout=1200`: `L17 postcondition` in 541 s (c23) | 300+ s |
| x7a `*p = t; return p->m[1][1];` / x7aw | verified / postcondition | verified / `L15 postcondition` | 89/95, 96/95 s |
| x7b `*p = t; return v[i].m[1][1];` | verified | verified | 92/93 s |
| x7c (constant `&v[1]`, full body) / x7cw | verified / postcondition | verified / `L17 postcondition` | 126/123, 127/133 s |
| x7d (plain local struct with a matrix, `u = t`) | verified | verified (depth 2, no array of structures) | 15/14 s |

Not built (all stop cleanly at their C line, exit 2, **no exit 3, no "verified"**; 0 s):
| Probe | Tag, line | Message (start) |
|---|---|---|
| n1_row_param `int a[][2][2]` | `unsupported_expression` L3 | "'a' is a pointer to int[2][2] (decision 0064 item 13: a pointer to an array is the type of a row parameter and of nothing else) (a row parameter's copy is read only as the base of an element)"; also a parameter row |
| n2_range_of_W `owns_range(p, n)`, `p[e].m[j][l]` | `unsupported_expression` L8, L10, L11 | L8 "a range permission atom over structures whose element holds an array member that is not an array of scalars standing directly in it, or an `owning` or `ref_to_uninit` member (decision 0064 item 7: M4.5e1e2 parts D and E)"; L10, L11 "the element of a pointer to a structure with an array member that is not an array of scalars standing directly in it ... (decision 0064 item 2: ... part E, M4.8)" |
| n3_global_cube | `unsupported_expression` L3 | "the global 'g' is an array of int[2][2] (decision 0064 item 2: depth 3, an array of arrays of arrays, is Part E's slice 4, and depth 4 or more is M8)" |
| n4_global_W `struct W gv[2]` | `unsupported_expression` L7 | "the global 'gv' is an array of struct W, whose elements hold an array member that is not an array of scalars standing directly in the element (decision 0064 item 2, depth 3: M4.5e1e2 part E, slice 4)" |
| n5_cube_member | `unsupported_expression` L4 | "the member 'c' of the struct 'struct K' is an array of int[2][2] (decision 0064 item 2: depth 3 ... slice 4 ...)" |
| n6_member_array_of_W | `unsupported_expression` L8 | "the member 'w' of the struct 'struct K' is an array of struct W, whose elements hold an array member that is not an array of scalars standing directly in ..." |

Observations on words (for the test-mutator's registration): the out-of-bounds message for a member matrix counts indexes from the member, not from the object (`v[i].m[j][l]`: j is "first index ... outside v[i].m", l is "second index ... outside m[j]"; the element index of a write is reported as `reads v[i], whose index may be outside v`); the cube's say first/second/third (report 4). The statement "`d01w` once" holds (one error line in both modes).

Round 2 was needed because five round-1 rows tested the wrong thing (my `cell - 5` and `cell - i` arithmetic overflows on an unknown value, and my constant-index probe was folded by EDG); the table gives the round-2 rows.

## 3. Neutrality, rejections (lane `edg`, build of e2e2)
- `regen_vpr.py --out build/e1e2e-e2e2/proof/regen -j 12`: 7,491 expected, 7,491 written, 0 missing (34 s). `vprdiff.py` against the baseline (lane base's regen, copied): **7,439 identical, 0 differences, 0 unexpected**; 52 entries only in new = the same 26 programs x 2 modes as j1 (the cube's tests, matrix_member_split_cell_wrong).
- `rejections.py ... --base build/m4.5e1e2e-s0/rejected-base.txt` (s0 base): 2,711 runs, 4,061 lines, rc 1 (differences and the staging pin's MISMATCH, as in j1). **`rejections.py ... --base build/e1e2e-j1/rej.txt` (j1's own record): "identical to build/e1e2e-j1/rej.txt"**, so the differences from the s0 base are exactly j1's: question 395's six files, the staging pin (L25 now two `unsupported_expression`, not flipped), the four new cube pins; nothing else.

## 4. The VIR self-test of this build
`cerastes-vir-selftest build/e1e2e-e2e2/proof/vir`: rc 0, **3,498 lowering cases, 571 rejection cases, 0 problems**. Files: baseline 6,702; this build 6,996 (= 3,498 x 2); only in base 0; **differing among the baseline's 6,702: 0**; 294 new files = 147 new cases (the 40 of j1 and 107 of il47). **VIR_CASES_MIN must become 3498 at the il47 snapshot** (3391 at j1).

## 5. The lint of the j1 tree over the kept Viper
Run from build/m4.5e1e2e/e2e2/lintroot/ (`git archive refs/tmp/e1e2e-j1 scripts internal/decisions`), `python3 -I lintroot/scripts/lint_viper.py vpr/<mode>/*.vpr`. Files: vpr/c23, vpr/cxx20 (the 30 verifying probes' `.vpr` and `.map`: 26 of rounds 1 and 2, plus x7a, x7b, x7c, x7d), vpr/fail/{c23,cxx20} (the 41 failing probes that reached Viper). w7 (timeout) is in out/ only.
- Verifying probes: the tool's last line is `lint_viper: 140 problems in 30 files` (30 = the files it linted); 22 of the 30 carry problems, all of them shape (ii) probes; the lines are verbatim in lint-c23.txt and lint-cxx20.txt (identical modulo the path). The failing probes: 206 problems over the 41 files linted (lint-fail-c23.txt, lint-fail-cxx20.txt).
- By kind: (a) `method alloc_arr_struct_0_<W> is not the trusted array allocation of decision 0059 item 3: (an element that is a structure ...) ensures forall k, j, l ... acc(loc(member(loc(member(loc(block_of(r),k),<m>),j),0),l).v_int) is not one of the clauses of decision 0064 items 3 and 6` (one per probe, at the `alloc_arr_struct_*` line, where `<m>` is the matrix member's index: 0 for `struct M`/`WF`, 1 for `W`); (b) one `zero_arr_struct_0_W` of the same text in each probe with an initializer (s04, s04w, s04x); (c) `forall outside the shapes of decision 0059 ... a acc row of an exhale over 0 <= k && k < 2 of v_v__<n>, which is no local matrix of this method ... (decision 0064 item 17)` at the scope-exit `exhale`/`assert` rows (4 per probe, 8 where the structure also has a scalar array member or a loop runs); (d) **new kind** ``old[label] outside item 8's loop conjuncts of decision 0059 (the flags kept, the values kept)``: one per probe that has a loop over a shape (ii) object (i1v*, r1v*, s12, s12b, r12a: 15 files in all), the loop invariant's value row for a cell.
- **Cube-only and depth-2 probes: clean.** None of i1c_kept, i1cm_measure_cell, r1ck_kept_returned, r1cmw_measure_range_only, t1_bool, t2_enum, t3_ptr, x7d_local_struct_store appears in the lint output (checked by file): no problem on a cube-only probe. Every problem is on a probe with `struct W v[2]`-style storage (shape (ii)), i.e. the expected gap (no rule yet) plus one new kind, (d).

## What did not run
`run_tests.py`; `check.sh`; `format.sh --check`; the lint of the il47 tree's own `scripts/` (the j1 lint, as asked); a Silicon run of w7 in c++20 with the longer timeout (c23 only); a re-run of any probe on a quiet box (times are upper bounds); probes of `bool`/enum/pointer cubes in loops or with invariants; row-parameter, global and member forms of the cube beyond their clean rejection (not built); shape (ii) probes of calls in loops; `cerastes_old`. The throwaway scripts (mk.py, mk2.py, lane_one*.sh, runall*.sh, proof.sh, runlong.sh) are in build/m4.5e1e2e/e2e2/ and are not to be run again once the files exist.

## Lane `edg` at the end
Re-shipped `refs/tmp/e1e2e-edg3c` (= edg3, a new name for a clean ship), built rc 0: HEAD 8676519865, `git status --short` empty, `kOpenDepth3 {false}` in the lane's tree. The lane's ignored build/ holds build/e1e2e-e2e2/ (probes, proof, vpr), build/e1e2e-j1/ (the baseline copy for the proofs). Lanes `work`, `il`, `audit`, `base` untouched. Local: refs/tmp/e1e2e-e2e2 (1fa27e88c4), refs/tmp/e1e2e-edg3c.
