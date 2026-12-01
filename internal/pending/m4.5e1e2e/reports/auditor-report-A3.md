<!-- Audit round A3, saved by the orchestrator from the auditor's hand-back (2026-12-01); snapshot refs/tmp/e1e2e-a3 c260a8b0, lane edg -->

# Audit round A3 — snapshot c260a8b0 (refs/tmp/e1e2e-a3), diff `git diff 93761421 c260a8b0 -- src/`

**Verdict.** No blocking finding: I found no wrong program that verifies and no internal error. Three items stand before a commit: one registered pin now verifies (finding 1), one pairing has no test at any level and a mutant of it survives the whole self-test (finding 2), and slice 2 has no C-level test (finding 3). The diff adds no `inhale`, `assume`, `axiom` or trusted method.

What ran, all in lane `edg` (HEAD c260a8b0, `git status --short` empty at the start and at the end, `kOpenDepth3 {true}` at `src/backend/encode.cpp:10492`):

| Runs | What | Outcome |
|---|---|---|
| 385 | 197 probe files of mine, both modes | 22 exit 0, 112 exit 1, 251 exit 2, 0 exit 3 |
| 100 | 50 registered files copied from the snapshot's `tests/` | 49 files give their registered rows (`native-ok` not run); the staging pin is finding 1 |
| 926 | rounds A1 and A2's probes re-run against their saved outputs | 875 identical; 51 explained (below) |
| 11 | the long ones of those again with `--timeout=540` | same exit and rows as round A2 |

In six of my runs (three files, both modes: `y1/y01`, `y1/y01c`, `f1/f05`) a `bad_` function drew no row of its own: the row is on the declaration's contract and the run is exit 1 (note 9). Slowest probe: 68 s.

Probe directory: `~/cerastes-e1e2/edg/build/audit-A3/` (container `/work/cerastes/build/audit-A3/`), 695 MB. Local copies of every source, tool and output summary: `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/b67ed688-9281-42b6-bd22-6fb155e8c923/scratchpad/a3/` (this report: `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/b67ed688-9281-42b6-bd22-6fb155e8c923/scratchpad/a3/out/report-A3.md`). Paths below are relative to `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit3/` unless they start with a probe directory name.

## Findings

**1. should fix (invariant 1; stops `check.sh`; rounds A1 and A2's finding 1 in a new form).** `tests/memory/negative/matrix_reject_slice4_staging.c:2` expects `rejected cerastes-unsupported_type @ L25`. Slice 2a accepts L25 (`int row3(int a[][2][3], int n) { return n; }`), and the file now **verifies**: exit 0 in both modes, 23 and 25 s (`reg3n/`). That row is the file's only expectation left, so the file would stand with none. I did not find this file among the Part E flips of plan section 9 (lines 881–886), so I do not call the flip approved: it is the orchestrator's or the owner's.

**2. should fix (invariant 2; before the commit) — a range over matrices against a range over ROWS has no case at either level, and a mutant of it survives the whole self-test.** The rule is the general branch of `leaf_ranges_disjoint` (`src/vir/lower.cpp:12902-12912`), reached from the pairing rows of a call (`:14864`) and from the sequencing rows (`atoms_disjoint`, `:12851`, emitted at `:13108`). As built it is right in every probe (`s1/s1a_calls.c`, `p1/p1b_rows_matrices.c`, `z1/z03_trio.c`, `w1/w1b_clause.c`). By their names and their owner's report, the self-test's "row" cases pass a row as a range of SCALARS, none a matrix `c[i]` of the cube as a second parameter's rows (`int b[][3]`); I did not read the case bodies, and the mutant below is the evidence.
- Mutant m1, a scratch copy of `lower.cpp` in `build/audit-A3/mut/m1_matrix_vs_rows/` with one line added after `:12878`:
  `if ((ca2 != 0U && cb != 0U && cb2 == 0U) || (cb2 != 0U && ca != 0U && ca2 == 0U)) { return low::bool_lit(true); }`
- Its self-test states 3618 lowering cases, 581 rejection cases, 0 problems, and all 7,236 output files are byte-identical with the unmutated build's.
- With its driver, five functions of `s1/s1a_calls.c` that must fail draw no row: `bad_wm_wr`, `bad_wr_wm`, `bad_wm_wr0`, `bad_wm_rr`, `bad_rm_wr` (for example `wm(c, 2) + wr(c[1], 2)`).
- At a call the same mutant fails closed: `p1/p1b_rows_matrices.c` ends in exit 3, "Silicon's own check of the precondition of `g_mr`".
- The same two facts on the unmutated Viper (`v1/`): with the pairing row of `g_mr(c, 2, c[1], 2)` made `assert true`, Silicon reports "The precondition of method f_g_mr__1 might not hold … insufficient permission"; with the sequencing row of `wm(c, 2) + wr(c[1], 2)` made `assert true`, Silicon "finished verification successfully".

**3. should fix (invariants 2 and 8; before the commit) — no C-level test for anything slice 2 builds.** The diff adds no file under `tests/` for a matrix-row parameter (the 34 `matrix_depth3_member*` files are slice 1's). The table at the end names a positive and its failing twins per rule.

**4. should fix (message only; cause not isolated).** An access in code through a matrix-row parameter loses one `[0]` from its place text when the second or third index is the literal 0. Lines and categories are right. `y1/y03_messages.c`:
- `a[i][0][0] = 4;` → "writes `a[i][0]`, whose third index may be outside `a[i][0]`"
- `a[0][0][l] = 4;` → "writes `a[0][l]`, whose third index may be outside `a[0][0]`"
- `a[0][j][0] = 4;` → "writes `a[0][j]`, whose second index may be outside `a[0]`"
- also "forms `&a[n][0]`" (`c2/c2b_bounds.c`) and "this loop invariant reads `a[n][0]`" (`l2/l2c_inv_oob.c`).

Two controls print right: a depth-2 row parameter (`b[i][0]`) and a local cube (`c[i][0][0]`); contract reads print right too. The text builder is `elem_place` (`src/vir/vir.cpp:1160`); whether the cause is there or in the encoder's `c_text` I did not find out.

**5. note (owed at the join).** `scripts/check.sh:104` still says `VIR_CASES_MIN=3351`; the self-test states 3618 (reproduced), the number the owner's report 5 asks for.

**6. note (category words).** A loop-invariant read through the parameter with ANY index outside is `permission` ("this loop invariant reads …, which this loop does not hold"), never `out-of-bounds`: each of the three indexes, too high and negative, at entry and at the back edge (`l2/l2c_inv_oob.c`, ten functions; `f2/f2a_inv_row_decay.c`). True errors; record 0064 item 10 lists that wording only for a first index.

**7. note (messages and comments).**
- `src/vir/check.cpp:573-574`: the comment says the range atom is not gated by the new predicate; `:1991` gates it by `any_row_param_type`.
- `src/vir/check.cpp:5723-5735`: `holds_matrix_range` is unused (its owner says it is kept for 2i).
- The refusals of a matrix-row parameter's misuse say "a parameter `int a[][3]`" and "`a[i][j]`" (`n1/m14`, `m15`, `m16`, `m37`, `m39`); a global or member cube is still "Part E's slice 4" (`n1/g01`).
- `src/viper/selftest_cases28.inc:85`: the re-pointed `arr_rej_pointer_to_array_parameter` pins "a pointer to int[3]", a text every depth's message contains.

**8. note (cost; round A2's finding 4 stands).** Under a box load of 30 to 70, ten of round A2's slow runs passed the 300 s default; with `--timeout=540` they took 254 to 472 s with A2's verdicts, and `pi1/i_nested_8.c` again got none in 540 s. Nothing of slice 2 is near the limit.

**9. note (not of this diff; fail closed).** A declaration without a body whose `ensures` reads outside its range is reported at the declaration (`permission`, exit 1), and a false `check` after a call of it draws no row in that run. The same at depth 1 (`f1/f05_depth1_control.c`, `int *p`, `p[n]`), so it is older than this diff.

## What I checked, by checklist point

All files in both modes unless they carry `// mode:`. `ok_` functions verified and `bad_` functions failed with the category named, read per function from the error rows.

**1 — the row parameter.** The six spellings (`a[][2][3]`, `a[5][2][3]`, `(*a)[2][3]`, `mat *a`, `mat a[]`, `mat a[2]`) take a range, write a cell, and are called from a cube and from a forwarder (`f1/f06`). Each index too high and negative, symbolic: `out-of-bounds` with the right ordinal (`c2/c2b`); a constant inner index outside is EDG's #175, an error. One past the end only at the last index. Too many matrices, a symbolic count that may pass the cube, a negative and a huge count: `permission`; zero with `n > 0` required: `precondition`. A cube of four with three passed keeps the fourth. A declaration without a body: value, lost value and count twins (`c2/c2c`). Pairwise distinct bounds (`int a[][3][4]`, `x1/x16`) and bounds of 1 (`x1/x17`). Inner-bound mismatches are all exit 2 at the line: another inner shape (#167), a typedef'd one, a cast, `void *` in C, `int (*a)[][3]` in C, a composite of two declarations, a matrix to a matrix-row parameter, a cube to a row parameter, `&m` of a matrix in four storages, `&c[1]`, `&c[0]` (`n1/m41`–`m50`, `g15`–`g20`). Two declarations whose inner bounds differ: #147 in C; in C++ they are two overloads.

**2 — contract reads and `f__wf`.** Framing: thirteen reads outside the range, the matrix or the row (constant, symbolic, negative, before the atom, with no atom, not returned, the other parameter's shape) are `permission` at the clause; a count that may be zero frames nothing (`w1/w1c`, `q2/q2a`). Ghosts: a `requires` on one cell does not guard a division by a cell differing in the first, the second or the third index, by another formal's cell, by a row parameter's, a scalar range's or a cell atom's (`division-by-zero`); three vacuity detectors report a division by a term that is zero (`w1/w1b`). The tie holds under `reads_range` (constant and symbolic cell) and fails under `owns_range`, for each index, for swapped symbolic indexes, another third index, two formals, and a `reads` on the other parameter only (`w2/w2a`). `cerastes_old` and `decreases` with a twin per index (`w1/w1d`). The same twins at depth 2 for `a[i][j]`, `g[i][j]` and `p->m[i][j]` (`w1/w1e`): the changed `same_elem_base` still separates them. By reading: every consumer of an element key goes through `elem_key` (`lower.cpp:7860`, root and every row index by `same_elem_base`, `:7781-7810`, then the cell index) and `elem_ref` → `param_row_cell`.

**3 — alias traps** (each `permission` at the pairing row, with its verifying neighbour): a cell in the matrices (first, last, symbolic); a row as scalars (whole, from the middle, its last cell, symbolic); **a matrix of the cube as the second parameter's rows** (whole, one row, matrix 0, symbolic); one cube twice and overlapping both ways; `owns`/`reads` mixes; three places at once; a marked cell; a range of pointer cells as `int **`; through a forwarder (cell, symbolic cell, row, the range twice, overlapping); a returned cell (`permission` at the `return`). Two cubes, a structure atom and a range over structures beside the cube verify with a failing vacuity twin. A function that holds two `reads` ranges cannot prove them apart.

**4 — amounts.** `reads_range` twice on one cube in one call; a `reads_range` holder passing the range on, twice in one call, with a cell and with a row inside it, and in a loop: verify, values kept, the range returned; its write afterwards is `permission`; vacuity twin fails (`z1/z02`, `p1/p1c`).

**5 — loops.** The fill with three loops and its three index twins; a cell kept by a written invariant while other cells are written, lost when written by name or at a symbolic index; a wrong entry value per index; a measure; an owning callee in the loop loses the value (with and without an invariant, on a parameter and on a local cube), a reading callee keeps it; another range's cell kept; `do`, `for`, `break`, `switch`; a cell pointer; row decays in an invariant (`q == a[0][1]`, `*a[0][1]`, two rows unequal) with six failing twins; a range over rows of two cells beside matrices of two rows (the changed `same_leaf`); false `check`s after and inside loops fail.

**6 — sequencing.** 43 `unsequenced` rows at their lines: two calls (own/own, own/read, read/own, overlapping, matrix against rows, against scalars from three starts, against a cell, symbolic), a call beside a read, a write, `++`, a cell pointer and a row pointer, on a forwarded parameter, as call arguments, under `?:`. Read/read pairs and disjoint pairs verify. After `,`, `&&` and `?:` a read sees the callee's value and the old value's claim fails.

**7 — what is not built.** 209 one-form runs (`n1/`, 107 files): 204 are exit 2 at a C line; the five others are two legal spellings that verify (`*a[0][1]`, `2[a[0][1]]`; value twin in `x1/x18`) and one C++ run where two declarations are two overloads. A range over `struct W` in 29 forms (in code, in `requires`, `ensures`, `decreases`, `cerastes_old`, an invariant; a declaration; typedef'd; matrix first; two matrices; beside an array member; nested; guarded; marked; `p[0]` under `owns(*p)`; unatomed; beside a matrix range; C++); global, `static` and member cubes and arrays of `struct W`, also as arguments; markers, `owning(n)`, `pure`, `restrict`, `const`; array-valued reads and null tests in a contract; `&a[i]`, `&a[i][j]`; a matrix `a[1]` to a row callee; a guarded range; every other use of the parameter as a value; a pointer to a matrix as a local, result, member, cast. Applications and quantifiers over a cell or a row of the range are rejected (`q1/`).

**8 — existing programs.**
- Text: this snapshot's self-test output is byte-identical with all 6,996 files of `build/e1e2e-lm-t47/vir` and with 7,057 of the 7,058 of `build/e1e2e-lm-il81/vir`; the one that differs is `e1e2f_mprange_two_owns_calls_in_one_expression_fail.vpr`, as its owner says. Those two directories are another agent's in lane `edg`; I read them only, and take them for il47's and il81's outputs by name and file count.
- Verdicts: of 926 re-runs, 875 equal round A2's saved output line for line. The 51 others: 16 are the reworded refusal text; 24 are forms slice 2a opens (the staging pin in two copies, and ten of round A1's `i_*` row-parameter probes, each read and right); 11 ended at the 300 s limit and match at 540 s.
- By reading: `contract_row` is unchanged for a depth-2 parameter (one array level) and false for a plain pointer (`row_base` gives no root, `src/vir/vir.cpp:1228-1271`); `range_row_amount`'s `same_leaf` differs only where a row's cell count equals a matrix's row count; every `cells2` parameter defaults to 0.

**9 — round A2's items.** Finding 2 is met (`matrix_depth3_shapes_wrong.c` gives its row and no warning). The three element shapes: 27 cases exist and give their headers through Silicon; mutant m2 (`elem_mat_perm` with the path `{0}`, `lower.cpp:3124`, a scratch copy) fails 21 of the 27, the owner's number. The two backstops by reading (`check.cpp:4861-4866`, `:3160-3166`) with their rejection cases (`selftest_cases38.inc:1401`, `:1418`, `:1431`). Finding 1 is finding 1 above.

## Reproduced

- `cerastes-vir-selftest`: 3618 lowering cases, 581 rejection cases, 0 problems.
- The 120 new lowering cases (93 `e1e2f_mp*`, 27 `e1e2f_w{d,m,n}_*`) through the pinned Silicon, run directly: each gives exactly its header.
- Byte identity against the two output directories named under point 8.
- The owner's "what stands behind each pairing row" (the callee's precondition), and the record's "nothing stands behind the sequencing rows".
- The owner's mutation il95m1 (21 of 27).
- 13 registered depth-3 positives and 27 negatives (non-member) and 9 depth-2 row and matrix tests: as registered.
- No `inhale` or `assume` in the 203 Viper files kept from my probes; their only axioms are the four `Block` axioms.

## Not reproduced

- Byte identity against the base cd6ffb4c; the 7,439-program regeneration; `rejections.py`.
- The owners' other mutations (il63m, il66m1, il66m2, il72m1, il72m2, il74m, il77m, il80m, il93m, il95m2, il96m, il105m).
- The Mac compile, `format.sh`, `run_tests.py`, `check.sh`, `lint_viper.py`, anything on macOS, `native-ok`.
- The 34 `matrix_depth3_member*` tests (not this round's). Of `tests/` I ran 50 files only.

## Not read

- `lower.cpp` outside the diff's hunks and `leaf_in_range`, `atoms_disjoint`, `leaf_ranges_disjoint`, the access-pair loop (`:13020-13120`), the call's atom records (`:15730-15885`), `contract_row` to `elem_key`, `contract_read`'s framing, the tie branch, `range_row_amount`, `range_places`, `inv_read_at`.
- `check.cpp` outside the hunks, the pointer predicates, the parameter rule, the range-atom rule and `row_whole_argument`.
- The bodies of `selftest_cases38.inc` (case names only). `encode.cpp` (unchanged). `lint_viper.py`.
- Record 0064 outside items 3, 7, 8, 10, 11 and 13. The plan outside section 7's audit lists and lines 870–890. The test-mutator's reports, edg-backend reports other than 2, il-analyst reports 1 to 3.

## Disclosures

- On the Mac: reads, file writes in my scratchpad (sources, tools, this report), one Python generator and two inline Python edits of my own probe files, and tar/base64 through `scripts/box_lane.sh run edg`. No project tool ran there. Nothing was written to the repository.
- In the lane, outside the tree: everything is under `build/audit-A3/`. I compiled a scratch copy of `src/vir/lower.cpp` twice under `build/audit-A3/mut/` and linked it there against the lane's existing objects; `ninja -t commands` only printed. Nothing in `build/cmake` or the tree was written.
- Removals, all of files of my own making or files that did not exist: `rm -f` of a not yet existing `build/audit-A3/prev.b64` and of my scratch `libvir.a`; four `*.strictinit.out` copies deleted from my staging copy of round A2's outputs (the originals are untouched, and those four runs were not repeated); `sed -i` on my own copies (a `// mode:` line added to the eleven files in `prevlong/`; one line removed from two scratch files on the Mac); one `mv` of a directory of mine inside `build/audit-A3/`.
- Leftovers: `build/audit-A3/reg3/` (a first copy with two name collisions, never run) and `prev.b64`.
- No permission was denied. The advisor was consulted at the start and before this report.

## Probes of mine that are not evidence

- Replaced by a corrected file: `w1/w1a_tie.c` (my `(void)a;`; see `w2/w2a`), `c1/*` (#175 on my constant indexes; see `c2/`), `l1/l1c`, `l1/l1e` (see `l2/`), `y1/y19`, `y1/y21` (a literal `\n` from my generator; see `z1/z01`).
- Wrong expectations of mine, where the tool is right: `c2a` `ok_call_all` (six owning calls in one expression; see `f1/f06`), `c2c` `ok_forward_fewer`, `y1/y12` and the helpers `g_mr_rr`, `g_mm_rr`, `g_mc_rr` (overflow of my sums); `x01` `ok_caller`, `x04` `main`, `x09` `ok_call_two_reads`, `x11` `ok_local_cube_beside` (claims my callees or loops do not make); `x08b` `ok_e_range_fact` (the enumeration's range is 0..3); `x08c` `ok_p`, `z04` `pp`, `x09` `ok_unatomed_unused`, `y23` `ok_use` (a pointer used without `live`).

## Load-bearing probe texts

Callees of `s1/` (and, by name, of the tables below):

    int wm(int a[][2][3], int n)
        CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
        CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
    { (void)n; a[0][1][2] = 7; return 0; }
    int rm(int a[][2][3], int n)      /* reads_range(a, n), r == a[0][1][2] */
    int wr(int b[][3], int n)         /* owns_range(b, n), writes b[0][2] = 8 */
    int rr(int b[][3], int n)         /* reads_range(b, n), r == b[0][2] */
    int ws(int *p, int n)             /* owns_range(p, n), writes p[0] = 9 */
    int wc(int *q)                    /* owns(*q), writes *q = 6 */

Finding 2's five (`s1/s1a_calls.c`, each `unsequenced` at its line on `int c[2][2][3] = {};`):

    return wm(c, 2) + wr(c[1], 2);    return wr(c[1], 2) + wm(c, 2);    return wm(c, 1) + wr(c[0], 1);
    return wm(c, 2) + rr(c[1], 2);    return rm(c, 2) + wr(c[1], 1);
    /* verify: */ return wm(c, 1) + wr(c[1], 2);    return rm(c, 2) + rr(c[1], 2);

The same pairing at a call (`p1/p1b_rows_matrices.c`; `g_mr` owns `(a, n)` over `int a[][2][3]` and `(b, m)` over `int b[][3]`):

    g_mr(c, 2, c[1], 2);  g_mr(c, 1, c[0], 1);  g_mr(c, 2, c[1], 1);  g_mr(c, n, c[i], 2);   /* permission */
    g_mr(c, 1, c[1], 2);                                                                      /* verifies */

The tie and its twins (`w2/w2a_tie.c`; the first verifies, each other is `division-by-zero` at its `ensures`):

    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][1][2] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r == 0 || r == 10 / a[1][1][2]))
    /* twins: owns_range in both clauses; a[0][1][2], a[1][0][2] or a[1][1][1] in the requires */

A vacuity detector for a shared ghost (`w1/w1b_clause.c`; `division-by-zero`):

    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[0][1][2] == 5 && a[1][1][2] == 7 && 10 / (a[0][1][2] - 5) == 0)

An invariant read outside (`l2/l2c_inv_oob.c`; `permission` at the clause; `j == 2`):

    CERASTES_INVARIANT(0 <= i && i <= 3 && (a[0][j][0] == a[0][0][0] || a[0][j][0] != a[0][0][0]))

Distinct bounds at a call (`x1/x16_distinct_bounds.c`; `set` ensures `a[i][j][l] == v` over `int a[][3][4]`):

    int c[2][3][4] = {};  set(c, 2, 1, 2, 3, 9);
    CERASTES_CHECK(c[1][2][3] == 9);      /* verifies; c[1][2][2], c[1][1][3], c[0][2][3] each fail */

## Probes fit to become C-level tests

Times are the slower mode on the shared box. A positive is `ok_<name>`, a failing twin `bad_<name>`.

| Rule | File in `build/audit-A3/` | Positive (verified) | Failing twins (category) | Time |
|---|---|---|---|---|
| the six spellings, called and forwarded | `f1/f06_spell_calls.c` | `ok_call_all`, `ok_forward_spellings` | `bad_call_all` (`postcondition`) | 21 s |
| bound rows in code | `c2/c2b_bounds.c` | `ok_rw`, `ok_one_past_last`, `ok_cell_pointer` | `bad_first_high/neg`, `bad_second_high/neg`, `bad_third_high/neg`, `bad_one_past_second/first`, `bad_row_pointer_past` (`out-of-bounds`); `bad_reads_write`, `bad_one_past_deref` (`permission`); `bad_no_atom_read/write` (`lifetime`, `null-dereference`) | 11 s |
| typedef'd and sized spellings' bounds | `c2/c2a_spell.c` (drop its `ok_call_all`) | `ok_s1` … `ok_s6` | `bad_s2_outer_is_no_promise`, `bad_s6_typedef_second`, `bad_s4_typedef_third` (`out-of-bounds`) | 15 s |
| distinct bounds; bounds of 1 | `x1/x16_distinct_bounds.c`, `x1/x17_ones.c` | `ok_set_get`, `ok_one` | `bad_set_other_first/second/third` (`check`), `bad_get_swapped` (`postcondition`), `bad_set_*_past` (`precondition`), `bad_set_count_past`, `bad_one_count` (`permission`), `bad_one_index`, `bad_one_index_third` (`out-of-bounds`) | 10 s |
| calls, counts, forwarding, a declaration | `c2/c2c_calls.c` (bound `ok_forward_fewer`'s sum) | `ok_cube`, `ok_cube4_partial`, `ok_cube_sym_count`, `ok_forward`, `ok_ext`, `ok_extw` | `bad_cube_too_many(_reads)`, `bad_cube_sym_count`, `bad_forward_past`, `bad_forward_reads_to_owns`, `bad_ext_past` (`permission`); `bad_cube_zero` (`precondition`); `bad_cube_uninit`, `bad_cube_part_uninit` (`uninitialized`); `bad_forward_value_lost`, `bad_ext_value`, `bad_extw_lost`, `bad_return_more` (`postcondition`); `bad_vacuity_after_calls` (`check`) | 17 s |
| counts of zero and below | `y1/y04_counts.c`, `q2/q2a_zero_count.c` | `ok_zero`, `ok_frame_guarded`, `ok_caller_zero`, `ok_caller_two` | `bad_negative`, `bad_huge`, `bad_frame_zero`, `bad_inv_zero` (`permission`); `bad_zero_then_claim`, `bad_caller_two` (`postcondition`) | 15 s |
| framing of contract reads | `w1/w1c_frame.c` | `ok_frame_last`, `ok_frame_other_shape` | thirteen `bad_frame_*` (`permission`) | 14 s |
| ghosts per cell | `w1/w1b_clause.c` | `ok_same_cell` | `bad_first/second/third`, three `bad_vacuity_*`, `bad_two_formals(_owns_reads)`, `bad_matrix_vs_rowparam/scalar/cell` (`division-by-zero`) | 16 s |
| the tie | `w2/w2a_tie.c` | `ok_tie_reads`, `ok_tie_sym` | `bad_tie_owns`, `bad_tie_first/second/third`, `bad_tie_sym_swapped`, `bad_tie_sym_other_third`, `bad_tie_two_formals`, `bad_tie_reads_not_returned` (`division-by-zero`) | 16 s |
| `cerastes_old`, `decreases` | `w1/w1d_old_dec.c` | `ok_old`, `ok_dec`, `ok_caller_sees_old` | five `bad_old_*`/`bad_unchanged_*`, `bad_caller_*` (`postcondition`); `bad_dec_other_cell` (`termination`) | 16 s |
| pairing: a cell, scalars | `p1/p1a_cell_scalar.c` (bound the helpers' sums) | `ok_mc`, `ok_mc_sym`, `ok_mc_rr`, `ok_ms` | `bad_mc_inside(_first)`, `bad_mc_sym`, `bad_mc_ro`, `bad_mc_or`, `bad_ms_row/mid/last_cell/sym` (`permission`); `bad_mc_rr_value` (`postcondition`) | 22 s |
| **pairing: rows, matrices (finding 2)** | `p1/p1b_rows_matrices.c` (split it), `z1/z03_trio.c` | `ok_mr`, `ok_mr_sym`, `ok_mr_ro`, `ok_mr_rr`, `ok_mm_two_cubes`, `ok_mm_rr_same`, `ok_mst`, `ok_msr`, `ok_trio`, `ok_two_shapes` | `bad_mr_inside(_first/_one_row)`, `bad_mr_sym`, `bad_mr_ro`, `bad_mr_or`, `bad_mm_same`, `bad_mm_overlap(2)`, three `bad_trio_*` (`permission`); `bad_mr_rr_value` (`postcondition`); `bad_vacuity_pairs` (`check`) | 62 s, 25 s |
| pairing through a forwarder; two `reads` | `p1/p1c_forward.c` | eight `ok_fw_*`, `ok_oo_disjoint` | five `bad_fw_*` (`permission`), `bad_fw_reads_two_to_owns` (`permission`), `bad_rr_assume_disjoint(_rows)`, `bad_rr_write_through_other` (`check`) | 34 s |
| pairing at a return | `p1/p1d_expr_return.c` | `pick_out` | `pick_in` (`permission` at the `return`) | 23 s |
| amounts | `z1/z02_amounts.c` | `ok_reads_holder_cell_inside`, `ok_reads_holder_row_inside`, `ok_reads_holder_loop`, `ok_owner_lends_twice_then_writes` | `bad_reads_holder_write_after` (`permission`), `bad_vacuity_reads` (`check`) | 25 s |
| loops: the fill | `l1/l1a_fill.c` | `ok_fill` | `bad_fill_first/second/third` (`out-of-bounds`), `bad_fill_reads` (`permission`), `bad_fill_vacuity`, `bad_fill_body_vacuity` (`check`), `bad_fill_value_claim` (`postcondition`) | 15 s |
| loops: invariant and measure reads | `l1/l1b_inv.c`, `f2/f2a_inv_row_decay.c` | `ok_inv_reads`, `ok_inv_owns_other_written`, `ok_measure`, `ok_inv_deref_row` | `bad_inv_written(_sym)`, `bad_inv_deref_row_written` (`invariant-preserved`); six `bad_inv_entry_*`/`_value`/`_eq_other`/`_ne_same` (`invariant-entry`); `bad_inv_no_atom`, `bad_inv_deref_row_second_high/first_high` (`permission`); `bad_measure_other` (`termination`) | 20 s |
| loops: an index outside in an invariant | `l2/l2c_inv_oob.c` (split it) | `ok_inv_in_bounds` | ten `bad_inv_*` (`permission`) | 68 s |
| loops: callees, other ranges, forms | `l1/l1d_callee.c`, `l2/l2e_forms.c`, `f1/f01_same_leaf.c` | `ok_loop_reads_callee`, `ok_loop_owns_callee_outside_inv`, `ok_cube_loop_reads_callee`, `ok_other_range_kept`, `ok_do0`, `ok_do`, `ok_for`, `ok_break`, `ok_switch`, `ok_ptr_in_loop`, `ok_rows2_beside` | `bad_loop_owns_callee_keeps`, `bad_cube_loop_owns_callee`, `bad_other_range_written`, `bad_ptr_in_loop` (`postcondition`); `bad_loop_owns_callee_inv` (`invariant-preserved`); `bad_do_third` (`out-of-bounds`); `bad_rows2_write(_matrix)` (`permission`); three vacuity twins (`check`) | 30 s |
| **sequencing: two calls (finding 2)** | `s1/s1a_calls.c`, `s1/s1b_calls2.c` | `ok_rm_rm`, `ok_wm_other_cube`, `ok_wm1_wr_c1`, `ok_wm1_ws_c1`, `ok_wm1_wc_c1`, `ok_rm_rr`, `ok_rm_rs_rc`, `ok_sym_wm_wr`, `ok_sym_wm_wc` | 21 `bad_*` (`unsequenced`) | 16 s |
| sequencing: a call beside an access; forwarded | `s1/s1c_access.c`, `s1/s1d_forward.c`, `f1/f07_guarded_call.c` | `ok_rm_cell_read`, `ok_wm_outside_read`, `ok_sym_wm_cell`, four `ok_fw_*`, `ok_guarded` | 16 `bad_*` (`unsequenced`); `bad_fw_reads_two` (`permission`) | 19 s |
| sequenced forms and statements | `s1/s1e_sequenced.c`, `q1/q07_and_chain.c`, `x1/x13_conditional_calls.c` | `ok_comma`, `ok_and`, `ok_cond`, `ok_stmt`, `ok_stmt_reads_keeps`, `ok_chain`, `ok_args_outside`, `ok_loop_cond`, `ok_ternary_reads`, `ok_if_outside` | eleven `bad_*` (`postcondition`); `bad_args` (`unsequenced`); `bad_vacuity` (`check`) | 16 s |
| cell types | `x1/x08a_bool_cells.c` | `ok_b`, `ok_b_caller` | `bad_b_caller`, `bad_b_caller_lost` (`postcondition`), `bad_b_int_cube` (`permission`) | 9 s |
| beside other atoms | `x1/x03_struct_range_beside.c`, `x1/x05_forall_pure_beside.c`, `x1/x02_heap_beside.c` | `ok_caller`, `ok_loop`, `ok_forall_beside`, `ok_pure_beside`, `ok_caller_row_as_q`, `ok_heap` | `bad_caller_value`, `bad_heap_value` (`postcondition`), `bad_loop_vacuity` (`check`), `bad_caller_row_inside`, `bad_forall_only_matrix` (`permission`) | 19 s |
| C++ | `z1/z06_cxx.cpp` | `ok_cxx` | `bad_cxx` (`postcondition`), `bad_cxx_seq` (`unsequenced`) | 8 s |
| not built | `n1/w01` … `w30`, `g01` … `g20`, `m01` … `m50`; `q1/q01` … `q06`; `z1/z05` | — | `rejected` at the line (tag in each `.out`) | < 1 s |
