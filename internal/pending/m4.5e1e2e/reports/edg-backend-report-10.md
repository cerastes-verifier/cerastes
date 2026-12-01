# edg-backend report 10: Part A (lint of tm-f1 over il110), Part B (kOpenDepth3 split by position, edg4), Part C (end-to-end probe of slice 2, e2e3)

2026-12-01. Lane `edg` was not touched; every run was in lane `il`, which is back on a clean ship of il110 (end of report). Part A's answer went to the orchestrator as a message when it was done.

## Findings that need attention, first
1. **No probe verified where it must fail, no exit 3** (Part C and the Part B probes: 36 programs x 2 modes, 4 of them my superseded round-1 probes; exit statuses 0, 1 and 2 only).
2. **The staging pin `matrix_reject_slice4_staging.c` now VERIFIES at L25 in a3's tree** (il110's lowering builds the row parameter `int a[][2][3]`): `rejections.py` against j2's record shows its two `unsupported_expression` rows at L25 replaced by `<verified>` in both modes. That is slice 2's expected flip of the pin's last row, not an encoder effect (the same row parameter verifies in the draft pair, bp3).
3. **Tags of the three closed positions are not all `unsupported_type`** (Part B): the encoder says `unsupported_type` for statics and the compound literal, but the existing channel for a range atom is `unsupported_annotation` and for a member is `unsupported_declaration`; they were the channels before the split too (see Part B's table). If the pin for (3) or (5) must register `unsupported_type`, the channel itself would change: not done.

## PART A: the lint of tm-f1 over il110's whole self-test output (3,618 cases)
Lint = scripts/lint_viper.py of refs/tmp/e1e2e-tm-f1 (d1957893), from a `git archive` scratch tree in lane `il` build/e1e2e-lm-f1/, glob form over build/e1e2e-il-il110 (7,236 files, not regenerated). `lint_viper: 1255 problems in 3618 files` (3,618 = files linted), rc 1. Verbatim: build/m4.5e1e2e/lintmeas/il110-vir.txt.
**(1) Clean:** all 3,351 older cases, all 62 `e1e2f_cube_*`, all 85 `e1e2f_wmat_*`, all 8 `e1e2f_mp_*`, and the A2 shapes `e1e2f_wm_*` (10: a matrix beside an array member) and `e1e2f_wn_*` (6: a matrix beside a nested member). The one exception outside the contract-range family: **11 `e1e2f_wd_*` cases (an element with TWO matrix members): 109 lines (allocation 11, `forall` outside the shapes 92, `old[label]` 6)**, which is the known two-matrix refusal.
| Family | Cases | With problems | Lines |
|---|---|---|---|
| older | 3,351 | 0 | 0 |
| e1e2f_cube_* | 62 | 0 | 0 |
| e1e2f_wmat_* | 85 | 0 | 0 |
| e1e2f_mp_* | 8 | 0 | 0 |
| e1e2f_wm_*, e1e2f_wn_* | 10 + 6 | 0 | 0 |
| e1e2f_wd_* (two matrix members) | 11 | 11 | 109 (ALLOC 11, FORALL 92, OLD 6) |
| e1e2f_mprange_* | 23 | 23 | 299 (N1 216, N2 83) |
| e1e2f_mpair_* | 34 | 34 | 528 (N1 384, N2 144) |
| e1e2f_mploop_* | 28 | 27 | 319 (N1 232, N2 87; the clean one is `invariant_unframed_fail`) |
By kind: N1 "the row ranges `j` ... which no length fact of this `requires`/`ensures`" 832 lines (416 + 416); N2 (`forall` outside the shapes, "`len(...)==2` is not `len(member(<chain>, <literal>)) == 1`", the two-level length fact) 314; `forall` outside the shapes (the shape (ii) tail, wd only) 92; allocation method 11; `old[label]` 6. No other kind.
**(2) The loops (e1e2f_mploop_* and the loops of e1e2f_mpair_*):** 847 problem lines (N1 616, N2 231), **every one at a `requires`, `ensures` or `assert` line; none on an `invariant` line**. The two families carry 331 `invariant forall` lines (mploop 283, mpair 48), 115 of them `old[label]` kept rows (100 and 15), and the lint flags **0 of them**: no kept-flag site, no "values kept / flags kept" conjunct. No guard site: every N1 row has the plain bounds antecedent `offset <= k < offset + n && 0 <= j < 2 && 0 <= l < 3`. Amount rows: 88 of the N1 lines (mploop 64, mpair 24) are `acc(..., amt_0)` rows and draw the same N1 text as the full-amount rows. Every line of the 847 is an N1 or N2 line by construction (the two kinds are the only ones). So slice 2's loops need only the ordinary range rules (accept the two-level length fact, then the three-binder rows).

## PART B: kOpenDepth3 split by position: BUILT (snapshot refs/tmp/e1e2e-edg4 = 12de854bac, src/backend only, parent edg3)
Possible, because every array type is seen through one function, `array_vtype`, whose callers know the position. Done in src/backend/encode.cpp only (the worktree's copy now has it: 133 changed lines, format-clean with the pinned clang-format; the pre-change file is build/m4.5e1e2e/encode.edg3.cpp.keep).
- **Six switches and an enumeration** `DepthSite {Local, RowParam, StructRange, Static, Member, Literal}` with `kOpenDepth3Local {true}`, `kOpenDepth3RowParam {true}`, `kOpenDepth3StructRange {false}`, `kOpenDepth3Static {false}`, `kOpenDepth3Member {false}`, `kOpenDepth3Literal {false}` (the array compound literal's type is none of the five positions, so it is a sixth and stays closed), `depth3_open(site)`, `open_index_depth(site)`; `kOpenDepth3` and `kOpenIndexDepth` are gone.
- `array_vtype` gained a trailing `DepthSite site = DepthSite::Local` (passed on in its row recursion; its two depth checks use `open_index_depth(site)`; its element-structure test passes `depth3_open(site)` as the new `matrix_ok` argument of `vir_element_arrays_not_direct`). Callers: automatic local array = Local (default), pointer-to-row (a row parameter) = RowParam, `global_array_vtype` (globals, `static` locals) = Static, the structure member = Member, array compound literal = Literal. `struct_element_pointee_reason` and `range_element_reason` use `StructRange`. The guarded-range branch (`param_range`) is on when RowParam or StructRange is open.
- Messages of a closed position: `a leaf path of three index steps in a global or `static` local | in a member of a structure | in an array compound literal's type: not built; decision 0064 item 13 ("Three dimensions"), the planning that follows this session decides it`; the two element/range texts say the same ("... which the element index makes three: not built, decision 0064 item 13 ..."). Depth past three stays "M8, decision 0064 item 2".
- **Proof.** Mac compile (`lockf ... cmake --build build/cmake`, -Werror): rc 0, log build/m4.5e1e2e/logs/edg4-mac-build.log. Lane `il` on refs/tmp/e1e2e-a3e4 (41d88ffa15 = a3 with edg4's encoder; `git diff --stat` against edg4 over src/backend: empty): built rc 0, status empty. `regen_vpr.py`: 7,577 expected, 7,577 written, 0 missing. **`vprdiff` against the baseline: 7,439 identical, 0 differences** (138 entries only in new); **against j2's regeneration: 7,511 identical, 0 differences** (66 only in new = a3's added tests): the split changes no program that reaches Viper. `rejections.py --base .../s0/rejected-base.txt`: 2,713 runs, 4,071 lines, the differences are j1's/j2's plus the new test `matrix_depth3_member_whole_values_reject.c` (six `unsupported_type` rows at L28, 37, 45, 53, 60, 67 = its header) and the staging pin (finding 2); **against j2's record (j2-rej.txt): only those two (the new file and the staging pin's flip)**.
- **One probe per position** (src build/m4.5e1e2e/e2e3/src/b*, outputs out/):
| Position | Probe | Result (both modes) |
|---|---|---|
| (3) range over structures with a matrix member | `struct W *p; owns_range(p, n); p[e].m[j][l]` | rejected L8 `unsupported_annotation` ("`cerastes_owns_range` over structures whose element has a leaf path of two index steps, which the range's own index makes three: not built, decision 0064 item 13 ..."), L10 and L11 `unsupported_expression` ("an element of a pointer to a structure with a leaf path of two index steps ... not built, decision 0064 item 13") |
| (4) global cube | `int g[2][2][2];` | rejected L3 `unsupported_type`; same for a global `struct W gv[2]` (L7), a `static` local cube (L5), a `static` local `struct W v[2]` (L10), a global through a typedef (L4) |
| (5) cube member | `struct K { int c[2][2][2]; }` | rejected L4 `unsupported_declaration` ("an array member this version cannot read (...a leaf path of three index steps in a member of a structure: not built; decision 0064 item 13 ...)"); same for `struct K { struct W w[2]; }` (L8) |
| array compound literal | `(int[2][2][2]){...}` | rejected L5 `unsupported_type` ("... in an array compound literal's type: not built ...") |
| (1) local cube / local `struct W v[2]` | write and read at symbolic indexes | verified (8 / 7 s) |
| (2) row parameter | the draft `array_rows_param_depth3` | verified (16 s) |
All rejections exit 2 in 0 s.

## PART C: e2e3, the end-to-end probe of slice 2 (lane `il`, tree a3e4; sources build/m4.5e1e2e/e2e3/src and src2; outputs out/, out2/; times c23/c++20 on a box at load 9 to 17, outside the test budget)
| Probe | Expected | Got (both modes) | Time |
|---|---|---|---|
| bp3_row_param_draft (`put(int a[][2][3], ...)`, `owns_range`, contract read, `put(c, 2, ...)`) | verified | verified | 16/16 s |
| c01w_draft_wrong (`a[i][j][l] == 6`) | postcondition at L14 | `L14 postcondition` | 9/9 s |
| c02_spellings: `int a[][2][2]`, `int a[3][2][2]`, `int (*a)[2][2]`, a typedef'd `M a[]` (`typedef int M[2][2]`), each `owns_range(a, n)`, write `a[0][1][1] = 3`, contract read in `ensures` | verified | verified (4 functions) | 10/9 s |
| c02w (the four with `== 4`) | 4 x postcondition | exactly four: `put_a` L8, `put_b` L15, `put_c` L22, `put_d` L31 | 10/11 s |
| c03a/b/c: first, second, third index out of bounds (`i <= n`, `j <= 2`, `l <= 2`) | out-of-bounds, once each | `L6 out-of-bounds: writes a[i][j][l], whose first index may be outside the object a points into` / `... second index may be outside a[i]` / `... third index may be outside a[i][j]` | 7 s each |
| d04_reads_range (`reads_range`, `ensures reads_range && r == a[i][j][l]`) | verified | verified | 9.5 s |
| d04w (`... + 1`) | postcondition | `L5 overflow: signed int addition may overflow` and `L7 postcondition` (my `+ 1` on an unconstrained cell overflows first; the postcondition error is there too) | 10/10 s |
| c04x_reads_range_write (`a[0][0][0] = 1` under `reads_range`) | permission | `L6 permission: writes a[0][0] without owning it: the object it points to may have ended` (wording: names `a[0][0]`, not the cell `a[0][0][0]`) | 5/5 s |
| d05_call_count_right (`get(c, 2)`, local cube of two matrices) | verified | verified | 10/10 s |
| d05w_call_count_too_many (`get(c, 3)`) | error at the call | `L11 permission: calls get, which needs to read c[0..3), without the permission to read it` | 9/9 s |
| c06_forwarded / c06w (`fwd` calls `put`; `== 7` / `== 8`) | verified / postcondition | verified / `L12 postcondition` | 7/7, 7/7 s |
| c07_loop_invariant_reads (loop over the matrices, invariant `a[0][0][0] == 1`, loop writes `a[i][1][1]`) | verified | verified | 9/8 s |
| c07w (`== 2`) | invariant-entry | `L9 invariant-entry` | 10/9 s |
| c07x (the loop writes `a[i][0][0]`, the claimed cell) | invariant-preserved | `L9 invariant-preserved` | 12/12 s |
| c08_two_ranges_two_cubes (`two(c1, 2, c2, 2)`) | verified | verified | 14/15 s |
| c08w_two_ranges_one_cube_twice (`two(c1, 2, c1, 2)`) | permission | `L16 permission: passes c1[0..2) and c1[0..2) to two, which may be one object, once to own it` | 14/14 s |
| c09_range_beside_cell_other_object (`h(c, 2, &x)`) | verified | verified | 10/10 s |
| c09w (`h(c, 2, &c[0][0][0])`) | permission | `L16 permission: passes c[0..2) and c[0][0][0] to h, which may be one object, once to own it` | 10/10 s |
My own probe errors (round 1, not tool findings): c04, c04w, c05, c05w stated `reads_range` in the `requires` only and read the cells in the `ensures` (the contract reads cells without owning them: `L5 permission: the contract of get reads a[i][j][l] without owning it`), redone as d04/d05 with the atom in the `ensures`. Not probed: a call with a local cube whose count is one too FEW; `reads_range` called with a cube; the c++20-only forms.
Kept Viper and maps for the test-mutator: **build/m4.5e1e2e/e2e3/vpr/{c23,cxx20}/** (10 verifying probes each, `.vpr` and `.vpr.map`) and vpr/fail/{c23,cxx20}/ (13 failing probes each); the lint was not run over them (not asked).

## Lane `il` at the end
Re-shipped refs/tmp/e1e2e-il110b (= il110, a new name for a clean ship) and rebuilt: HEAD 6f00b5b09c, `git status --short` empty, build/e1e2e-il-il110 (the self-test output) untouched. Extra ignored directories left in its build/: e1e2e-lm-f1, e1e2e-a3e4, e1e2e-e2e3. Lane `edg` never touched in this task. Local throwaway refs: refs/tmp/e1e2e-a3e4, refs/tmp/e1e2e-il110b; the deliverable ref is refs/tmp/e1e2e-edg4.

## What did not run
`check.sh`, `run_tests.py`, `format.sh --check` over the whole tree (only encode.cpp, which conforms; src/vir/check.cpp is the il-analyst's and does not), the lint over e2e3's Viper, a Silicon run of the new rejection test beyond `rejections.py`, any change to check.cpp or the lowering, the staging pin's header (the orchestrator's flip).
