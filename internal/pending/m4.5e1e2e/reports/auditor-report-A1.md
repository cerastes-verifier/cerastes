<!-- Audit round A1, saved by the orchestrator from the auditor's hand-back (2026-12-01); snapshot refs/tmp/e1e2e-a1 a5995ae1 -->

# Audit round A1 — snapshot a5995ae1 (refs/tmp/e1e2e-a1), diff against cd6ffb4c

**Verdict.** No blocking finding. No wrong program verified and no exit 3 in 384 verify runs in the audit lane (41 verified, 94 with errors, 249 rejected). Two items stop a green `check.sh` as the snapshot stands: the slice-4 staging pin's tag at L25 (finding 1) and an unlisted front-end warning in one registered negative (finding 2). The diff adds no `inhale`, `assume` or `axiom`; the only new trust is `alloc_arr_mat_*` and `zero_arr_mat_*`.

**Lint step, item 1: stands.** One comment is stale (finding 6).

Probe directory, lane `audit` on the box: `~/cerastes-e1e2/audit/build/audit-A1/` (container path `/work/cerastes/build/audit-A1/`).
- `reg/`: copies of the 31 registered files and their outputs.
- `p1`, `p1b`, `p1c`, `p2` … `p8`, `p7b`: probe programs, each with `<file>.<mode>.out`, `.vpr`, `.vpr.map`.
- `q/`: question 395's six files.
- `lintsrc/`: real units L1–L4, H1–H3, G1, G2 with their Viper.
- `lintbase/`: `git archive cd6ffb4c scripts internal/decisions` (the base lint).
- `lint/vc/`: the differential's outputs. `vir/`: the self-test's output. `tools/`: my scripts.

Generators and local copies of the probes are in `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/b67ed688-9281-42b6-bd22-6fb155e8c923/scratchpad/a1/`.

Disclosure: on the Mac I ran only reads (`git diff`, `grep`, `sed`), two plain Python file generators (`gen_p2.py`, `gen_p4.py`) and tar/base64 to ship the probes. No project tool ran there. Nothing was written to the repository, nothing deleted. The advisor timed out once at the start and answered once at the end.

Paths below are relative to `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit/` unless absolute.

## Findings

**1. should fix (fail closed; stops `check.sh`) — the slice-4 pin's row differs, and with the gate open the encoder rejects none of the unbuilt depth-3 storages.**
`tests/memory/negative/matrix_reject_slice4_staging.c:2` expects `rejected cerastes-unsupported_type @ L25`. The snapshot prints two rows at L25, both modes, tag `cerastes-unsupported_expression`:

    line 25: error #cerastes-unsupported_expression: 'a' is a pointer to int[3][2] (decision 0064 item 13: a pointer to an array is the type of a row parameter and of nothing else) ...
    line 25: error #cerastes-unsupported_expression: parameter 1 of 'row3' is a pointer to int[3][2] (...)

Any pin needs both rows. The cause is general: `kOpenDepth3` (`src/backend/encode.cpp:10492`) opens every storage at once, so `check.cpp` is the only refusal of what slice 1 has not built. Item 13's "What is built" paragraph says such a form stays rejected "by the encoder at its C line and by `check.cpp`, with its pin".

Measured on 58 one-form files (`p2/g_*`, `h_*`, `i_*`, `j_*`), both modes — all exit 2 at a C line, none exit 3, none verified:
- a global, file-`static` and `static` local cube (used or not);
- a cube member (local, pointer, global, unused);
- shape (ii) as a local, global, `static` local, member, range, `p[0].m[..]` and `p[0].a` under `owns(*p)`;
- the row parameter in five spellings, with and without atoms, and as a called declaration.

The tags are `unsupported_expression` throughout. The messages still say "is Part E's slice 4" (`src/vir/check.cpp:680-681`, `:647`). For the owner: per-storage rejections in the encoder, or the record and the pin changed.

**2. should fix (stops `check.sh`) — `tests/memory/negative/matrix_depth3_shapes_wrong.c` draws an unlisted front-end warning.** The verdict is the registered one (`out-of-bounds` at L14, both modes). The front end also prints

    "…/matrix_depth3_shapes_wrong.c", line 12: warning #550-D: variable "b" was set but never used

The file has no `frontend-warning` line, and `tests/README.md` (lines 308–312) says any unlisted warning fails. It is the only registered depth-3 file whose printed warnings differ from its listed ones.

**3. should fix (invariants 2 and 3: tests, not behaviour) — rules of this slice with no C-level pin or failing twin.**
- No file under `tests/` pins the `check.cpp` refusals of finding 1's forms, except L25 above.
- The new rule at `src/vir/check.cpp:4605-4613` (a cube cell in a loop invariant or measure) has only the self-test case `e1e2f_rej_cube_cell_in_loop_invariant`. My `p2/j_inv_cell_rej.c`, `j_inv_cell_sym_rej.c`, `j_measure_cell_rej.c`, `j_inv_row_decay_rej.c`, `j_inv_cell_addr_rej.c` are rejected at the annotation's line.
- The alias traps through a cube have no failing case at either level, by case name and by the registered files. The texts are under "Load-bearing probe texts".
- The reach rule has no C-level failing twin (the self-test has `e1e2f_cube_loop_write_loses_values_fail`). `p1c/d_loops.c` has twelve.
- Sequencing in the first and second index has no C-level failing twin; `p1b/e_seq.c` and `p3/r_seq2.c` have them.

**4. should fix (lint item 2: a residue per kind of leaf).** `scripts/lint_viper.py:1289-1296` (`_own_int_range`), measured by in-memory mutation of real `program_start` text (`lintsrc/G1.cpp.c++20.vpr`, both lints):
- The eight fixed integer fields: every non-own range is refused now and was not before. Tried: int as `-128..127` and upper bound 5, long as int, schar as uchar, ushort as uchar; on a scalar global, a 1-D array and a structure leaf.
- An enumeration leaf: `0 <= v <= 0` and `0 <= v <= 1` pass where the enumeration's own row is `0 <= v <= 3`, on a scalar global, an array and a structure leaf. The test is only `lo <= 0 <= hi`.
- A literal outside the type (`v_schar == 5000`) passes both lints.
- A field outside `VIEW_INT_RANGES` takes any of the ten standard ranges (by reading; no such field arose in my units).
- On the fixtures `real_gmat_unknown_value`, `real_gu_unknown_cells`, `real_gsarr_unknown_cells_fail`, `real_gtsarr_unknown_fail`, `real_gsarr_bool_leaf_unknown`, the quantified groups (matrix cells, array-of-structure leaves) were already own-range under the base lint. Item 2 adds the structure row's scalar leaf.
- Pointer and `bool` leaves: not tested.

**5. note (known in-progress gap) — the snapshot's lint has no rule for the cube's Viper.** `python3 scripts/lint_viper.py build/audit-A1/reg/*.vpr` gives 552 problems in 52 files: `alloc_arr_mat_*` "is not the trusted array allocation", `zero_arr_mat_*`, and the three-binder rows as "`forall` outside the shapes". Until the rule lands, the two new trusted contracts are pinned only by the self-test text checks in `e1e2f_cube_rw` and `e1e2f_cube_zero_fill`. Record item 17 asks for their clause sets in the lint.

**6. note — stale comment on the lint wrapper.** `scripts/lint_viper.py:1419-1422` says "a line is a problem only when every run reports it". The code combines per group (declaration, receiver root), as `lint_vpr`'s docstring says.

**7. note (record against build; sound) — type positions of shape (ii) are open while its objects have no rows.** `p8/v_typeops.c`: `sizeof(struct W[2]) == 56`, `typedef struct W WA[2]; sizeof(WA) == 56`, `sizeof(int[2][2][3]) == 48` verify, and `sizeof(struct W[2]) == 28` fails. Item 13 ("A type with no object behind it") says these positions open only in the build that gives such objects their rows. Shape (i) has rows; shape (ii) does not. No object exists, and the values are the front end's.

**8. note — a range callee that keeps one cell cannot be written.** Checklist point 3's first case is rejected by older rules:
- `requires owns_range(q, 3)` with `ensures owns_range(q, 2)`: `unsupported_annotation`, "another count than the `requires` atom" (`p8/v_keep_one.c`, L6).
- `ensures owns(*q)` beside it: `unsupported_annotation`, "a range beside a cell atom of its parameter" (`p8/v_keep_one_cellform.c`).

What remains is "keeps all": the registered `matrix_depth3_lent_kept_lifetime.c` (three `lifetime` rows, as expected) and my `bad_kept_cell_read` (`permission` at the read).

**9. note — question 396's predicate: I found no position it misses.** `p4/`, 17 files, `struct W { int a; int m[2][2]; }`, both modes:
- The question-396 text (`unsupported_type`) at the C line: `v[i] = v[j]`, `t = v[i]`, `v[i] = t`, `struct W u = v[i];`, `take(v[i])`, `return v[i];`, `p[0] = q[1]`, `struct W t = gv[i];`, C++ `W u{v[i]}; W x(v[i]); auto y = v[i];`.
- The older "an element of an array of structures initialized from a value" (`unsupported_declaration`): `struct W v[2] = {t, t}`, `= {t}`, `= {{…}, t}`, `struct W u[2] = {v[1], v[0]}`, `struct Z z = {{t, t}, 3}`, and the C++ form.
- `struct W *p = &v[i]; t = *p;` (`w14`) is not stopped by the encoder, as the record says. Today `check.cpp`'s refusal of `v` stands there alone; the pair is owed with shape (ii).

**10. notes on the lint, not of this diff** (base and new agree):
- (a) The plain-atom site is not tied to any allocation. In the one-type unit `lintsrc/L2` (`struct B { int n; int a[4]; }`, `owns(*q)`): `ensures` rows at 3 against `requires` at 4 pass (N4); 3 throughout passes (N5); 7, which no allocation states, passes (N6). This is question 380's family. For a function with a body Silicon checks the `ensures`; for a declaration without a body nothing does.
- (b) `lintsrc/G2.cpp` verifies and its Viper draws 5 lint problems under both lints. It is a C++ unit with five external globals: a `long` matrix, a structure with a matrix member, a structure with an array member, an array of structures, an array of structures with an array member. Lines 61–64 give "the length facts of the array of structures `GB_…` are not followed by its row group"; line 65 gives "the first row is not the value permission …". I did not look for the cause.

**11. note (question 395).** No row was lost.
- `matrix_row_truth_const.cpp`: 90 → 84 `rejected` rows, 22 warnings, 1,061 lines before and after, 13 lines changed (6 expect rows, the `#include`, 6 body lines replaced one for one).
- `matrix_row_truth_const_c.c`: 90 → 84 and 96 → 90, 1,136 lines, 19 lines changed.
- Both edited files and both `_linux` files, run in the lane, give exactly their listed (tag, line) rows and warning lines: 84/22, 84/90, 6/0, 6/6.
- In the two `static`-local functions the `assert` line became a read (`k = sm[1][0];`, `k = sm[1][2];`), not a comment.
- The `_macos` files could not be run here; on Linux they give the Linux tags, as they must. The header of `matrix_row_truth_const_assert_c_macos.c` says its six `frontend-warning` rows are "not yet measured on macOS".

## What I checked, by checklist point

**(T) 1 — the trusted text** (read in `reg/matrix_depth3_matrix_pass.c.c23.vpr`): it is the record's.
- Block length `n`, the liveness cell, one nested length clause (`forall k … len(member(loc(B,k),0)) == R && (forall k1 :: { loc(member(loc(B,k),0),k1) } … == C)`).
- One quantifier each for `v_`, `d_` and `!d_` over `k, j, l`, with the cell as trigger. `zero_arr_mat` takes and returns `v_` and `d_` once each.
- Each (receiver, field) once. The receiver is injective in (k, j, l) by `loc_inv` and `member_inv`.
- Satisfiable: `bad_vacuity_false` (`check(1 == 2)` after three cubes) fails, and so do the two value twins.
- Two shapes never share a method: `alloc_arr_mat_int_3_4` and `_4_3`. `long`/`int` and `short`/`int` give two methods.
- Each wrong index is caught against its own cube's length. `int a[2][3][4]` beside `int b[5][3][4]`, which share a method with two `n`, fails at the first index. Bounds of 1 (`[1][1][1]`, `[2][1][3]`, `[1][3][1]`) work.

**(T) 2 — addresses and bounds.**
- Negative and high index at each of the three steps, read and write: `out-of-bounds` with the right ordinal and object.
- One past only at the last index. `*p` of a one-past pointer: `permission`.
- A row pointer `p = c[1][j]`: `p[4]` and `p[-1]` fail. `p[2]` from `&c[1][1][2]` fails; it never reads the next row.
- `&c[i]`, `&c[i][j]`, `&c`, `*c`, `(int *)c`, `(int *)c[i]`, `void *q = c[i][j]`, `int (*q)[3] = c[i]`, `c[i][j] + 1`: rejected.
- `&c[0][0][4] == &c[0][1][0]` and `!=` both draw `pointer-comparison`. So do the depth-2 and depth-1 forms.
- Enumerator, macro, `sizeof` and product bounds, C++ `constexpr` bounds and typedef'd shapes (`cube`, `mat y[2]`, `row z[2][3]`, `rows3 w[2]`) bound the right index.

**(T) 3 — calls.** Count past the row or matrix, a row taken from a cell, and all 10 alias traps: `permission` at the call line. Values are lost exactly for the passed row or matrix and kept elsewhere, constant and symbolic. An uninitialized row or matrix to a `reads` callee: `uninitialized`. `must_init` over a row sets exactly that row.

**(T) 4 — loops.**
- A write by name, by `++`, by `+=`, in the condition, through a cell pointer, through a row pointer, by a row, matrix or cell callee, in an inner loop, in a `do`: each loses the claim.
- A read-only loop and a `reads` callee keep values. A `bool` cube written by name does not reach an `int` cube.
- Flags are not gained. An invariant `*q == 0` through a pointer into the cube holds when nothing writes it and fails when the body writes the cell by name.

**(T) 5 — sequencing.** Each of the three indexes; pointer against name; row pointer against name; constant against local; expression index. All `unsequenced` at the line, with the positive twin verifying. `c[i++][i][0] = 1` is `unsequenced_modification`. A whole-matrix argument beside `c[1][0][0]++` gives the incremented value to the callee (`check(t == 0)` fails). A read beside a call that writes its row is `unsequenced`.

**(T) 6 — scope exit.** A cell or row address used after the block, after `break`, after a `switch` case block, after `goto`, across iterations, and across two sibling scopes: `permission` or `lifetime`.

**(T) 7 — question 392's family.** An unatomed `q` beside the cube (write, read, compare); two `reads` atoms on one cell; `owns` plus `reads` on possibly one cell; the cube beside a structure with a matrix member through one callee with two row parameters; `pick` between a member cell and a cube cell. Right verdicts everywhere, no exit 3.

**(T) 8** — findings 1, 7 and 9.

**(T) 9 — shared hunks, by reading.** No depth-1 or depth-2 path changed.
- `elem_addr`: `outer.active` at a `row_elem` node needs a middle level; `level` is 2 exactly when one index is below.
- `elem_array_var`: Named with at least one index, which at depth 2 is exactly one.
- `split_candidates`, `arr_suffix`, the allocation dispatch, the scope-exit branch and the loop-place branch are all behind `is_matrix(element)`.
- `ap_*`: behind `cells2 != 0`.
- `row_whole_argument`: the new branch needs a Named root whose element is a matrix.
- `value_depth_closed`, `whole_value_too_deep`, `param_range`: need a depth-3 type or the gate.

**(L) 10 — item 1.**
- Argument. A variant run's table is the old table plus one variant's collided keys. A unit without a collision is one run, unchanged. A group is cleared only when one variant's run has no problem on any of its lines.
- Measured. A differential (`tools/variant_check.py`) over all 228 corpus files with newly clean lines (audit-E3a, E3b, S4). For each variant the unit is cut down (the other `alloc_struct_*` methods that state a collided key become comment lines) and the base lint is run. Result: 6,262 newly clean line numbers (the test-mutator counted 6,338 messages), 0 that no cut run leaves clean; 1,416 newly clean groups, 0 that no single cut run explains.
- Two filters. Problems that only the cut introduces, on lines the base lint did not report, are ignored. Groups the new lint still reports at another line are excluded (for example `q_q05_x`, still refused at L185). The 18 kept-flag lines and the 560 amount lines are inside those 228 files.
- One receiver at two types. `lintsrc/L4` has two range receivers of two types in one method (`struct A { int n; int a[3]; }`, `struct B { int n; int a[4]; }`): clean under the new lint, 26 problems under the base. `q`'s `ensures` at 3 with `requires` at 4 is refused (6 problems), and so is the mirror on `p`. The same on `L1`'s single-receiver methods: refused. A count neither type states (5): refused.
- Residue, as the test-mutator said. A receiver stated at the other declared type in every clause passes (`M2b`, `L4-swap`).
- Hiding. The scope-exit rule is tied to the allocation call by name, so a variant that lacks the key cannot clear it. With the array leaf's two marked rows and two exhales dropped at both exits, `H1` (types A, B, C; 3 variants), `H2` (one type) and `H3` (2 variants) all draw the same 4 problems under both lints: "the lifetime rows before a scope exit over `v_v__1` are not the rows of its allocation: missing (((1, 3),), 'd_int')".
- By reading only. A line's group is its first block term, so a line naming two receivers is judged under the first, and call rows over a temporary `t__N` form a group of their own. I found no emitted shape that exploits either.

**(L) 11** — finding 4. **(Q) 12** — finding 11.

## Load-bearing probe texts

Callees of `p1/c_calls.c` (bodies write one cell):

    void cell_and_row(int *p, int *q)      requires owns(*p) && owns_range(q, 3), ensures the same
    void two_rows(int *p, int *q)          requires owns_range(p, 3) && owns_range(q, 3)
    void cell_and_mat(int *p, int a[][3])  requires owns(*p) && owns_range(a, 2)
    void row_and_mat(int *p, int a[][3])   requires owns_range(p, 3) && owns_range(a, 2)
    void two_mats(int a[][3], int b[][3])  requires owns_range(a, 2) && owns_range(b, 2)

Calls on `int c[2][2][3] = {};`. Each of these draws `permission` at its line ("passes `c[1][1][1]` and `c[1][1][0..3)` to `cell_and_row`, which may be one object, once to own it"):

    cell_and_row(&c[1][1][1], c[1][1]);   cell_and_row(&c[i][j][1], c[k][m]);
    two_rows(c[1][1], c[1][1]);           two_rows(c[i][j], c[k][m]);
    cell_and_mat(&c[1][1][1], c[1]);      row_and_mat(c[1][1], c[1]);
    two_mats(c[1], c[1]);                 two_mats(c[i], c[k]);

These verify: `cell_and_row(&c[1][0][1], c[1][1])`, `two_rows(c[1][0], c[1][1])`, `cell_and_mat(&c[0][1][1], c[1])`, `row_and_mat(c[0][1], c[1])`, `two_mats(c[0], c[1])`.

Sequencing, each `unsequenced` at its line:

    c[i][j][l] = c[k][j][l]++;      c[i][j][l] = c[i][m][l]++;      c[0][j][l] = c[i][j][l]++;
    c[i][j][l] = c[i][j][l + x]++;  int *p = &c[1][1][1]; *p = c[i][j][l]++;
    int *p = c[1][1]; p[n] = c[i][j][l]++;

Loops (`p1c/d_loops.c`): after `while (i < 2) { c[0][i][0] = 5; i = i + 1; }` the check `c[0][0][0] == 0` fails. After `int *p = &c[1][0][2]; while (…) { *p = 5; … }` the check `c[1][0][2] == 0` fails. With `wmat2(c[i])` in the body, `c[1][1][2] == 0` fails.

Lint mutations (`tools/mutlint.py <base scripts> <new scripts> <vpr> <name> <spec>…`, in memory):
- `L4-q-ens-3`: `subin:105-120:(p_q__1.*)\(j < 4\)=>\1(j < 3)` and `subin:105-120:(p_q__1\), k\), 1\)\)) == 4=>\1 == 3`.
- Exit rows: `drop:^  (assert|exhale) forall k: Int, j: Int :: \{ loc\(member\(loc\(block_of\(v_v__1\), k\), 1\), j\) \}`.
- Enumeration: `subin:55-55:<= 3\)=><= 0)`.

## Probes of mine that are not evidence

- These are true in C and fail by the listed reach-by-field limit; they are fail-closed false alarms, not must-fail evidence: `bad_written_atom_value` and the first check of `bad_struct_and_two_cubes` (`p7/u_loops2.c`), `bad_range_after_loop` (`p1c/d_loops.c`).
- Probe bugs: `ok_index_types` (its postcondition ignores that `c[b][b][b]` may be the same cell); `ok_cell_marker` and `ok_row_marker` (I used `ref_to_uninit` where `must_init` was meant; `p8/v_must_init.c` is the right probe); the overflow rows inside my helper callees (`both`, `rw`, `rrows`, `two`, `get`); `setpp`'s lifetime row.
- `bad_escape_global` (`g_keep = &c[1][1][1];` under `owns(g_keep)`) verifies. So do the scalar, array and matrix controls on this build (`p1b/f_escape_controls.c`), and a later `*g_keep` or comparison fails. This is the existing design, not a finding.
- C++ rejected for reasons unrelated to the cube, so only the C half counts: `t_misc` (`(void)c[i][j]`), `u_heap` (`malloc` conversion), `r_index_types` (`char_subscripts`).

## Reproduced

- Lane state: HEAD a5995ae1, clean, `kOpenDepth3 {true}`.
- `cerastes-vir-selftest`: 3391 lowering cases, 555 rejection cases, 0 problems; 80 new files.
- The 31 registered files in both modes. All ten positives verify. Every negative has its registered category and line, except findings 1 and 2. Times 5–14 s.
- The base lint refuses the collision units and the new lint clears them: `tl2_l04_bad` 24 → 0 line numbers, `tg_g06c_bad` 19 → 0, real `L1` and `L4` 26 → 0.
- The test-mutator's twin (requires at one type, ensures at the other: refused).
- All five flipped lint self-tests have a refusing half (read in the diff).
- Slowest runs: `r_spell.c` 55 s (C), `G1.cpp` 40 s.

## Not reproduced

- Any mutation of the source. S5's finding 1 holds by reading only: the per-shape regexes of `src/viper/selftest_cases37.inc`, where a candidate without the row step now matches `row_slot_split`.
- The byte-identity of the 6,702 older self-test outputs; the 7,439-program regeneration; `rejections.py`.
- The 40 `e1e2f_` cases through Silicon; `test_lint_viper.py` (1,360 tests).
- Anything on macOS; `native-ok` of the ten positives; gate-closed behaviour; `run_tests.py` itself (not run, since it empties `build/vpr`).

## Not read

- The bodies of `src/viper/selftest_cases38.inc` (case names only).
- `lower.cpp` outside the diff hunks, `elem_addr`, `member_addr`, `array_place_hit`, `split_candidates`, the loop-place creation and the walkers over scope cells.
- `encode.cpp` outside the hunks, `struct_value_node`/`object_value` and the guarded-atom rule.
- `check.cpp` outside the type predicates, the `ElemAddr` case, `row_whole_argument` and `elem_key`.
- `lint_viper.py` outside the diff and `leaf_value`.
- Record 0064 outside the terms, items 1–6, 13 (lines 951–1232) and 17.
- Test-mutator reports 3 and 4, edg-backend report 1, il-analyst reports 7 and 10.
- The earlier audit reports, except S5's verdict and findings 1–5.
- The plan, except section 7's Round E line.
- `scripts/testdata/`.

