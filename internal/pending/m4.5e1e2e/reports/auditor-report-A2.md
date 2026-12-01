<!-- Audit round A2, saved by the orchestrator from the auditor's hand-back (2026-12-01); snapshot refs/tmp/e1e2e-a2 93761421 -->

# Audit round A2 — snapshot 93761421 (refs/tmp/e1e2e-a2), diff against a5995ae1

**Verdict.** No blocking finding. In 930 `cerastes verify` runs in the audit lane (469 of my 248 probe files, 4 more with `--strict-init`, 397 of round A1's probes, 60 of the registered files) no wrong program verified and none ended in an internal error. Fifteen runs ended in exit 3, every one the driver's own "Silicon did not finish within N seconds" (finding 4). The 212 Viper files kept from my probes hold no `inhale` and no `assume` (grepped over the final directory); their only axioms are the four tagged `Block` axioms. The diff adds no trusted method beyond the matrix-leaf clauses of `alloc_arr_struct_<n>_<tag>` and its zero fill. Two items of round A1 still stop `check.sh` (findings 1 and 2), and the C-level tests of this diff are owed before a commit (finding 3).

Probe directory: lane `audit`, `~/cerastes-e1e2/audit/build/audit-A2/` (container `/work/cerastes/build/audit-A2/`). Local copies of the sources, my scripts and this report: `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/b67ed688-9281-42b6-bd22-6fb155e8c923/scratchpad/a2/` (the report is `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/b67ed688-9281-42b6-bd22-6fb155e8c923/scratchpad/a2/out/report-A2.txt`). Paths below are relative to `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit/` unless they start with `build/audit-A2/` or `p<x>/` (the lane).

## Disclosures

- **A mistake of mine in the lane.** I ran `build/cerastes-vir-selftest --help`; the tool took `--help` as its output directory and wrote 6,996 files into `/work/cerastes/--help/` (untracked, at the lane's root). I moved that directory to `build/audit-A2/vir` (`mv`, nothing deleted) and used it as the self-test output. The line "3498 lowering cases, 571 rejection cases, 0 problems" comes from that run. `git status --short` in the lane was empty after the move and is empty now (HEAD 9376142).
- My first shipment left three macOS `._*` files in `build/audit-A2/tools/`. Four `*.strictinit.out` files in `pn/` were first written from the wrong directory (a "cannot open source file" text) and then overwritten by the right run.
- On the Mac I ran reads (`git diff`, `grep`, `sed`), plain file writes in the scratchpad (probe sources, helper scripts, the report), and tar/base64/ssh to ship them. No project tool ran there. Nothing was written to the repository and nothing deleted.
- No permission was denied. The advisor was consulted at the start and before this report.

## Findings

**1. should fix (stops `check.sh`; round A1's finding 1, not met).** `tests/memory/negative/matrix_reject_slice4_staging.c:2` expects `rejected cerastes-unsupported_type @ L25`. Both modes print two rows at L25 with the tag `cerastes-unsupported_expression`, as in round A1.

**2. should fix (stops `check.sh`; round A1's finding 2; your briefing says it is being fixed).** `tests/memory/negative/matrix_depth3_shapes_wrong.c` still draws the unlisted `warning #550-D` at L12 in both modes. The other 28 `matrix_depth3*` files give exactly their registered rows and warnings in both modes (56 runs). The snapshot has 29 files under that name, 10 positives and 19 negatives; with the staging file they are the 30 of the briefing.

**3. should fix (invariants 2 and 8; before the commit) — no C-level test for anything this diff builds, and one hole in the self-test's shapes.**
- `tests/` gained no file in this diff (nine files changed for cost). Shape (ii), the loop-invariant and measure reads of both shapes, and the cell types on shape (ii) have no C-level pair. Round A1's finding 3 stands as written.
- I found no C spelling that reaches the new rule at `src/vir/check.cpp:3668-3676`: 23 spellings through macros, parentheses, `*&` and the decay (`pm/`) and the two plain ones (`pb/b_r_07`, `b_r_08`) are rejected by the encoder first. Its only pin is the rejection case `e1e2f_rej_wmat_value_store_to_an_element_from_an_aggregate`.
- Every positive element structure in `src/viper/selftest_cases38.inc` is `{n, m}`, `{m, n}` or `{p, m}` (the `strukt(` calls at lines 759, 761, 1136, 1350, 1491, 1493, 1810, 1812, 2108, 2179, 2181, 2409, 2425, 2444, 2546). No case has two matrix members, a matrix beside an array member of scalars, or a nested by-value structure beside a matrix. Those are the shapes in which a matrix leaf read with another leaf's path or count would show; the owner's mutation il22m (path `{0}`) is caught only where `n` is member 0. At C level all three shapes gave right verdicts (`pa2/a_alloc.c`, `pc_s/c_inv_wmat_3.c`, `pi1/`, `pn/n_13`, `n_14`).

**4. should fix (cost; fail closed: exit 3) — single functions of built forms pass the 300 s default limit; I narrowed the cause but did not isolate it.**
- `struct WM { int n; int a[3]; int m[2][2]; }`, one function, C only with `--timeout=540`. What costs is holding both `struct WM v[2]` with its 16-value initializer and an initialized `struct WM t`:

  | In the function | Time | File |
  |---|---|---|
  | both, one check of 3 conjuncts, no store | 273 s | `pk2/k9` |
  | both, `*p = t` through `p = &v[1]`, two checks | 369 s | `pk/k3` |
  | both, the eight cells stored by name from `t`, two checks | 408 s | `pk/k6` |
  | the initialized `v` alone, eight stores of constants, two checks | 37 s | `pk2/k7` |
  | `t` beside a zero-filled `v`, two checks | 19 s | `pk2/k8` |
  | `t` beside a zero-filled `v`, `*p = t`, two checks | 77 s | `pk/k4` |

  So neither the pointer copy nor the array's initializer alone is the cause. `pa/a_init.c` agrees: 17 functions, each holding one array of structures with a matrix member and no structure local, nine of them with a complete nested initializer of 14 or 26 values, took 153 and 228 s as one file. With only the array member the pair takes 23 s (`pk/k1`), with only the matrix 38 s (`pk/k2`).
- With the initialized array and a `struct WM t` (zero-filled in the two copy-out functions) under the default limit, `*p = t`, its failing twin and the failing twin of `t = *p` gave no verdict in either mode (`ph1/h_copy_wm_3`, `_4`, `_2`); `t = *p` verified in 104 and 113 s. `*p = *q` (no `t`) and its twins for the same and for another element took 35 to 135 s; its twin for unknown elements failed as it must in C++ after 263 s and gave no verdict in C.
- A second shape passes the limit with no structure local: `struct O { struct I in; int m[2][2]; struct I out; int a[2]; }` (six leaf paths) with a 20-value initializer, C only with `--timeout=540`: 308 s for an initializer check, 453 s for its failing twin, 417 s for an invariant read, and no verdict in 540 s for that read's failing twin (`pi1/i_nested_5` to `_8`). On a zero-filled array that pair takes 31 and 73 s (`pn/n_13`, `n_14`).
- Record 0064 item 6's cost paragraph speaks of several arrays in one function; these are one array, with or without one structure. For the tests that follow: no initialized structure local of the element type beside an initialized array, a zero-filled array for the six-leaf element, and one function per file for these shapes.

**5. note (lint; a class of mutant the owner's batteries did not hold) — the clause comparison ignores grouping.** `norm_viper` (`scripts/lint_viper.py:1149-1170`) drops every grouping parenthesis, and `row_array_problem` (`:5565`, the nested branch at `:5582`) compares the normalized text. I rewrote the `!flag` clause of the real `alloc_arr_mat_int_2_3` from `(R1 && R2 && (0 <= l && l < 3)) ==> (!cell.d_int)` to `(R1 && R2 && (0 <= l)) && ((l < 3) ==> (!cell.d_int))`, the same tokens in the same order. The lint reports the file clean. The same holds for `alloc_arr_row_int_3`, so the property is older than this diff and the cube's rule inherits it. The rewritten clause states the left ranges for every instantiated cell. In two programs built to instantiate it outside the range (a pointer into a second, larger array read in a loop invariant) Silicon's verdict did not change: the false `check` was still reported. I did not find a program whose verdict it flips.

**6. note (lint, as the briefing asks) — the unchanged rules refuse shape (ii)'s text.** On `build/audit-A2/pa/a_init.c.c23.vpr` (three element types) the lint prints 128 problems: each `alloc_arr_struct_<n>_<tag>` with a matrix leaf "is not the trusted array allocation" at its first three-binder clause, the zero fill likewise, and 124 rows over a matrix leaf are "`forall` outside the shapes of decision 0059". `pl/l_wmat.c` gives 24. Fail closed; the lint step of `check.sh` is red for any shape (ii) test until the rule lands.

**7. note (what the cube's lint rules do with other cell types).** `pl/l_cube_types.c` (a `bool`, an enumeration, a pointer and a `long` cube, zero fills, and a loop whose invariant reads a `bool` and a pointer cell) is clean in both modes. Sixteen in-memory mutants of that text are all refused: the zero literal of each type, a value or flag field swapped for another declared field, the name's cell type, the name's bounds, the call's count (both directions), a duplicated allocation call, an exit row's range, a missing or narrowed clause of the zero fill, a widened range in the allocation.

**8. note (backstops in `check.cpp`; neither reachable from C today).**
- `place_through_index` (`src/vir/check.cpp:4829-4837`) does not look through a `ReportAt` node, as the walkers at `:6467`, `:6560` and `:6611` do. The encoder wraps macro text in `ReportAt`.
- `local_matrix_member_array_type` (`:674`) has no exclusion for a compound literal's hidden object; `:3144` excludes arrays of arrays only. The encoder rejects `(struct W[2]){}` (`pb/b_r_31`, `b_r_32`).

**9. note (messages).**
- `struct W *p = &v[2]; p->m[0][0]` reports two `out-of-bounds` rows that name `p->m` and `p->m[0]`, then `permission` (`pb2/b_ptr1_1.c`, `bad_one_past_elem_use`). A true error; the indexes named are not the ones outside.
- An invariant read whose index is a `?:` is worded "reads `the row[0]`" (`pc_s/c_inv_cube_2.c`, `bad_inv_oob_other_shape`).
- A store `v[i].m[j][l] = 4` with `i` outside words the element row "reads `v[i]`" (`pa2/a_alloc.c`, `bad_oob_elem_sym`); in an invariant it is "forms `&v[z]`".
- `src/vir/check.cpp:647` still says "an array member that is not an array of scalars standing directly in the element … slice 4" for a local whose element is refused, though a matrix member is now accepted there.

**10. note (the owner's two questions).** (1) Emitted for `v[i].m[j][l]`: "whose index may be outside `v`", "whose first index may be outside `v[1].m`", "whose second index may be outside `m[1]`". Consistent with `p->m[j][l]`; the record's bullet does not say it. (2) Confirmed: an element index outside the array in an invariant draws the element's `out-of-bounds` and the framing `permission` (`pc_s/c_inv_wmat_2.c`, `bad_inv_oob_elem`).

**11. note (fail closed).** Under `--strict-init` a shape (ii) local cannot be declared without an initializer: the plain declaration is `uninit_unmarked` and `CERASTES_UNINIT` on an array of structures is `unsupported_annotation` (M4.8, an older rule).

**12. note.** Round A1's finding 4 (the lint's enumeration range residue) is not touched by this diff and I did not measure it again. Its finding 5 is met for the cube (finding 7 above).

## What I ran, by checklist point

All files in both modes unless said. `ok_` functions verified and `bad_` functions failed with the category and line I name, read from the error table per function, not from exit codes.

**1 — the trusted text.** Read in `pa/a_init.c.c23.vpr` for `{n, a[6], m[2][3]}`, `{m[2][3], n}` and `{n, m1[2][3], m2[2][3]}`: per matrix leaf one quantifier each for `acc(v_)`, `acc(d_)` and `!d_` over `(k, j, l)`, trigger and receiver `loc(member(loc(member(loc(block_of(r), k), <m>), j), 0), l)` at the member's own index (2, 0, and 1 and 2); the nested length fact with `k1` under `forall k`; scalar and array leaves as before; each (receiver, field) once; the zero fill takes and returns the two permissions and adds the zero and the flag. Vacuity: a false `check` after a declaration, a zero fill, an initializer, a scope exit, in a loop body and after a loop fails in every element type tried (nine functions over shape (ii), four over cubes). Two structure types with matrices of other shapes in one function: each index fails against its own block (`pa2/a_alloc.c`).

**2 — access and bounds** (`pa2/a_alloc.c`, `pa2/a_addr.c`, `pg/g_23`, `g_25`). Each of the three indexes too high and the two inner ones negative, with a value fixed by a `requires` and with a symbolic one: `out-of-bounds` with the right words. `a[l]` beside `m[1][l]` with `l < 6`: the matrix's second index fails, the array's does not. Two matrix members: a cell of one is never the other's (`check`, `uninitialized`). One past the end only at the last index; `*q` of it is `permission`. `&v[i].m[j]`, `&v[i].m`, `&v`, `int (*q)[2] = v[1].m`: rejected. A row decay `q = v[1].m[1]`: `q[3]`, `q[-1]` fail. Typedef'd members, bounds of 1, C++ `W v[2]{}`: right.

**Length facts.** In the kept Viper a length fact of these shapes stands in four kinds of line: the `ensures` of the allocation; a function's `requires`, which its caller proves; a function's `ensures`, which its body proves (a declaration without a body is trusted for it, as for every clause of its contract); and loop invariants and `assert` rows, which Silicon checks. Nothing is inhaled. Where no fact exists the bound rows fail: `struct W *p = &v[2]; p->m[0][0]` draws both `out-of-bounds` rows (`pb2/b_ptr1_1.c`).

**3 — whole values** (`pb/`, `pb2/`, `pm/`, `pj_s/`, `pk/`, `pn/n_15`–`n_18`).
- Rejected at the C line with the object real: the 16 whole-value forms of `pb/b_r_01` to `b_r_16` and 23 spellings in `pm/` (`unsupported_type` for copies, arguments, results, `*&v[1]`, `*v`, `1[v]`; the older tags for `v[i] = f()`, a literal, `?:`, a comma, a discarded `(void)v[1]`, an array initialized from objects).
- Through `p = &v[i]`: `p->m[j][l]` read and written; `t = *p`, `*p = t`, `*p = *q` with `q` the same element, another, and unknown; an Aggregate and a partial Aggregate store; `*p = make()`; `take(*p)`; `return *p;`. For `struct W { int a; int m[2][2]; }` each has a verifying half and failing twins (wrong element, wrong cell, a kept value). The kept Viper of `*p = *q` reads the five source cells into temporaries, then stores (`pb2/b_ptr1_2.c.c23.vpr`); an array member is copied after them by `copy_arr_<t>` under `if (dst != src)`.
- With an array member beside the matrix (`struct WM { int n; int a[3]; int m[2][2]; }`): over a zero-filled array `*p = t` and `t = *p` have both halves (`pk/k4`, `pn/n_15` to `n_18`); over the 16-value initializer I hold `t = *p` verifying but no verdict for its twin, `*p = t` verifying only with the limit raised (369 s) and no verdict for its twin, and `*p = *q` with both halves for the same and for another element (finding 4). `{n, a[6], m[2][3]}` over a zero-filled array: `t = *p` has both halves (`pi_s/i_more_1.c`).
- A pointer that may point at an element or at a single `struct W` local, or into one of two arrays: right both ways (`pj_s/`).
- Calls (`pb/b_ptr2.c`): `owns(*p)` loses exactly the element passed (constant and symbolic index) and keeps the other; `reads(*p)` keeps all; a kept element is `permission` at the read and `lifetime` at the scope exit; two `owns` atoms on one element and on `v[i]`, `v[j]` are `permission` at the call; two `reads` atoms on one element verify; an element beside its own cell, row or matrix is `permission`, beside another element's verifies and loses that cell, row or matrix.

**4 — invariant and measure reads** (`pc_s/` 9 files, `pc2_s/`, `pc3/`). For both shapes: a cell the loop does not write keeps its value while the loop writes others; a cell written by name, a cell pointer, a callee or an inner loop (shape (ii) also by `++`, `p->` and a structure callee): `invariant-preserved`; a wrong entry value, another cube's, another element's, another member's, another matrix member's cell: `invariant-entry`; each index outside its block at entry and at the back edge, and the index valid in `a` or in the other matrix only: `out-of-bounds` against the right block; an unwritten cell: `uninitialized`; under `&&`, `||`, `?:`; in a measure (a wrong cell's measure is `termination`); `*q`, `q == &c[..]`, `q == c[1][1]`, `*c[1][1]`, `p->m[..]`, an index read from memory. A cell a callee kept: `permission` at the loop. Pure applications and `cerastes_forall` over a row, `cerastes_old` and `owns` of a cell in an invariant: rejected at the annotation. By reading: `array_place_hit`'s last conjunct is the equality with the leaf's own receiver, and the framing assert and the value chain use that one test (`src/vir/lower.cpp:6389-6446`, `:6599-6660`).

**5 — loops** (`pd_s/`, `pd2/`). A `bool` matrix member written in a loop by twelve routes (name, cell pointer, row pointer, `p->`, an Aggregate store through `p`, `*p = t`, a structure, row, matrix and cell callee, an inner loop, an assignment expression): the old value's `check` fails each time. A write of `v[i].n` keeps a `bool` matrix and a `reads` callee keeps all. The listed false alarm (a write of `v[i].n` loses an `int` matrix cell) is as listed, and an invariant keeps the cell. Flags are kept and not gained. By reading: the kept-value conjuncts are loop invariants Silicon checks (`:23496-23531`), so a wrong reach is a failed proof.

**6 — sequencing and question 392's family** (`pe_s/`). Twenty-two `unsequenced` rows at their lines: each index, constant against symbolic, two matrix members' same member, a cell pointer, `p->` against the name, two pointers, and a cell, structure, row or matrix callee beside an access or beside each other. Fourteen one-form files of the same cell under other spellings (and `v[i++].m[i][0]`) are each rejected or flagged at the line: `unsequenced_modification`, `unsequenced` for `[2 - 1]` and `[(int)1L]`, `unsupported_expression` for `(*v[0].m)[1]` and, in C++, for an enumerator index. Different members, different constant indexes and `reads` calls verify. The matrix as first member, an unatomed pointer, a pointer member into the same array, `pick`: right.

**7 — cell types** (`pf_s/`, `pi_s/i_more_1.c`). `bool`, enumeration and pointer cubes and matrix members, and one element with four matrices of four types: zero fill, the wrong twin, vacuity, `uninitialized`, the enumeration's `conversion` row at a store, null, uninitialized and dangling pointer cells, a pointer cell after a callee. A pointer cell cannot point into its own cube with the accepted types (its cells are `T *`); the nearest I ran are a pointer cube into a second cube, a pointer matrix cell at another element's scalar of the same array, and a pointer member into the same array's matrix.

**8 — forms not built.** Round A1's 58 one-form files re-run: unchanged but for the forms this diff builds. Mine (`pg/`, `pn/`, `pb/b_r_18` to `b_r_35`): a range over structures with a matrix member, `p[i].m[j][l]` under `owns`, a global, `static` local and member array of such structures, nested, cube-member, matrix-of-structures and `owning` elements, VLA, designators, elided braces, the markers on the array, on a structure pointer and on a row parameter: all exit 2 at a C line. Accepted, with right verdicts where a claim is made: `struct W *p = v;`, a typedef'd array type, C's `{0}`, `must_init` on a row and on a cell of an element, `CERASTES_REF_TO_UNINIT int *q = &v[1].m[1][1];`.

**9 — existing programs.** The 6,782 self-test output files of round A1 are byte-identical in this build (214 new). Of round A1's 395 probe outputs I re-ran 390: 372 are equal and 18 differ, all 18 forms this diff opens (three shape (ii) local forms, five invariant forms and `w14`, in two modes); all 140 kept `.vpr` are byte-identical. Not re-run: the four `_linux`/`_macos` files of question 395 and one `--strict-init` run. By reading: the cube's place has `leaf {0}`, so `ap_perm`'s text is `mat_perm`'s default; every `deep_slot`, `mat_perm` and `MatLeaf` site takes `ap.leaf` or `en.mat.path` except the cube's own (`:1433`, `:5758`); I found no second site of the `ap_perm` kind. `local_matrix_member_array_type` differs from `local_array_type(t, true)` only by `|| local_matrix_type(m.type)`, and both callers of `automatic_array_type` pass `true` (`check.cpp:3140`, `:4050`).

**10 — the lint.** Findings 5, 6 and 7.

## Reproduced

- Lane state: HEAD 9376142, `kOpenDepth3 {true}`, status empty.
- `cerastes-vir-selftest`: 3498 lowering cases, 571 rejection cases, 0 problems.
- The 107 new lowering cases through the pinned Silicon, run directly: each gives exactly its header's verdict (kind, reason and line).
- The registered files: 56 of 60 runs as registered; the four others are findings 1 and 2.
- Byte identity against round A1's build (above). The owner's "`ap_perm`" fix: by reading and by the probes with the matrix at member 0, 1 and 2.

## Not reproduced

- Any mutation of the source (il22m, il39m1, il39m2, il43m, il44m).
- Byte identity against the base cd6ffb4c; the 7,439-program regeneration; `rejections.py`.
- `test_lint_viper.py` (1,370 tests) and the owner's 25 + 140 + 1,224 lint mutants.
- `run_tests.py`, `check.sh`, `format.sh`, the Mac compile, anything on macOS, the gate closed.

## Read, and not read

- `lower.cpp`: I read the diff's hunks and, in full, `inv_row_elem`, `inv_member_elem`, `inv_read_at`, `array_place_hit`, `inv_framing_any`, the `ArrayPlace` helpers, `writes_in`, `writes_in_expr` and the loop conjuncts at 23440-23580. Nothing else of it.
- `check.cpp`: the diff's hunks, the type predicates at 556-717, `declare`, the `AddrOf` case and the `Store` case. Nothing else.
- `lint_viper.py`: the diff, `norm_viper` and the row rules at 5455-5608. Not `test_lint_viper.py`, not the fixtures.
- `selftest_cases38.inc`: the case names, the `strukt(` lines and the headers of the emitted files; not the bodies.
- `encode.cpp`: not read (unchanged).
- Record 0064 outside items 3 to 6, 10, 11 and 13's "Three dimensions". Test-mutator reports other than report 4's Part 2; il-analyst reports 1 and 2; edg-backend reports other than 3.

## Load-bearing probe texts

Element types used: `struct WF { int m[2][3]; int n; };` `struct WM { int n; int a[6]; int m[2][3]; };` `struct W2 { int n; int m1[2][3]; int m2[2][3]; };` `struct WD { int m1[2][3]; int k; int m2[3][2]; };` `struct W { int a; int m[2][2]; };` `struct WB { int n; bool m[2][3]; };`

One leaf never read with another's count (`pa2/a_alloc.c`; `out-of-bounds` at the second store, "whose second index may be outside `m[1]`"):

    int bad_oob_cell_as_array(int l)
        CERASTES_REQUIRES(0 <= l && l < 6)
    {
      struct WM v[2];
      v[1].a[l] = 1;
      v[1].m[1][l] = 4;
      return 0;
    }

Two shapes in one function (`out-of-bounds` at the second store only, against `u[1].m`):

    int bad_oob_two_types_shape(int z)
        CERASTES_REQUIRES(z == 2)
    {
      struct WD v[2];
      struct WM u[3];
      v[1].m2[z][1] = 1;
      u[1].m[z][1] = 2;
      return 0;
    }

A copy between two pointers into one array, elements unknown (`pb2/b_ptr1_2.c`; verifies; with `CERASTES_CHECK(v[i].m[1][0] == oi)` for the old `v[i]` value it fails):

    struct W v[2] = {{1, {{2, 3}, {4, 5}}}, {6, {{7, 8}, {9, 10}}}};
    struct W *p = &v[i];
    struct W *q = &v[j];
    int oj = v[j].m[1][0];
    int oa = v[j].a;
    *p = *q;
    CERASTES_CHECK(v[i].m[1][0] == oj && v[j].m[1][0] == oj && v[i].a == oa && v[j].a == oa);

A loop whose only write of the `bool` field is a whole-structure store through a pointer (`pd_s/d_reach_1.c`; `check` fails):

    struct WB v[2] = {};
    struct WB *p = &v[1];
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 2)
    CERASTES_DECREASES(2 - i)
    while (i < 2) {
      *p = (struct WB){0, {{false, false, false}, {true, false, false}}};
      i = i + 1;
    }
    CERASTES_CHECK(!v[1].m[1][0]);

An invariant that reads the other matrix member (`pc_s/c_inv_wmat_3.c`, with `m2[3][2]`; `invariant-entry`), and one whose index fits the other member only (`out-of-bounds`, "`m1[z][1]`, whose first index may be outside `v[1].m1`", `z == 2`):

    v[1].m1[1][1] = 4;
    CERASTES_INVARIANT(0 <= i && i <= 2 && v[1].m2[1][1] == 4)

    CERASTES_INVARIANT(0 <= i && i <= 2 && v[1].m2[z][1] == 0 && v[1].m1[z][1] == 0)

Sequencing through a pointer and through two callees (`pe_s/e_seq_2.c`, `e_seq_4.c`; `unsequenced` at each line):

    struct WM *p = &v[1];
    p->m[1][1] = v[1].m[1][1]++;

    return wmat(v[1].m) + wst(&v[1]);     /* owns_range(a, 2) beside owns(*p) */

The cost pair of finding 4 (`pk2/k9_t_beside_init_array.c`; verifies, 273 s):

    struct WM { int n; int a[3]; int m[2][2]; };
    int ok_t_beside_init_array(void)
        CERASTES_ENSURES(r, r == 27)
    {
      struct WM v[2] = {{1, {2, 3, 4}, {{5, 6}, {7, 8}}}, {11, {12, 13, 14}, {{15, 16}, {17, 18}}}};
      struct WM t = {21, {22, 23, 24}, {{25, 26}, {27, 28}}};
      CERASTES_CHECK(v[0].n == 1 && v[0].a[2] == 4 && v[0].m[1][0] == 7);
      return t.m[1][0];
    }

The lint's regrouped clause (finding 5), in `build/audit-A2/lint/regroup/cube_regroup.vpr`:

    ensures forall k: Int, j: Int, l: Int :: { CELL } ((((0 <= k) && (k < n)) && ((0 <= j) && (j < 2))) && (0 <= l)) && ((l < 3) ==> (!CELL.d_int))

## Probes of mine that are not evidence

- Wrong expectations of mine, where the tool's failure is the right answer: `ok_seq_consts` (the result is 2), `ok_seq_arrow` (the result is -1).
- Overflow rows in helpers or sums of mine: `two_r`, `ok_flags_kept`, `bad_check_written_incr`.
- `fa_written_scalar_matrix_claim` is the listed reach-by-field false alarm.
- The judge script mislabels functions that return a structure; I read those from the tables.

## Probes fit to become C-level tests

Each file ran in both modes; times are the slower mode on the loaded box. A positive is `ok_<name>`, its failing twins `bad_<name>`.

| Rule | File in `build/audit-A2/` | Positive (verified) | Failing twins (category) | Time |
|---|---|---|---|---|
| allocation, access, bounds per block | `pa2/a_alloc.c` | `ok_rw_distinct`, `ok_two_mats`, `ok_diff_shapes`, `ok_sym`, `ok_two_types` | `bad_check_rw_elem/row/cell/member`, `bad_check_two_mats` (`check`); `bad_uninit_other_mat/other_member/arr_from_mat` (`uninitialized`); 13 `bad_oob_*` (`out-of-bounds`); 3 `bad_vacuity_*` (`check`) | 22 s |
| addresses, one past, scope exit | `pa2/a_addr.c` | `ok_cell_addr`, `ok_one_past_last`, `ok_row_decay`, `ok_scope_reuse` | `bad_perm_one_past_deref` (`permission`); `bad_oob_one_past_row/elem`, `bad_oob_two_past_cell`, `bad_oob_row_decay_*` (`out-of-bounds`); `bad_ptrcmp_*` (`pointer-comparison`); `bad_lifetime_cell_kept` (`permission`), `bad_lifetime_row_kept` (`lifetime`) | 15 s |
| initializers and zero fill | `pa/a_init.c` (split it: 228 s as one file) | `ok_zero`, `ok_init_full`, `ok_init_partial`, `ok_init_first`, `ok_init_two`, `ok_init_side_effects` | ten `bad_check_*` (`check`), `bad_uninit_no_init` | — |
| `p->m[j][l]`, `t = *p` | `pb2/b_ptr1_1.c` | `ok_arrow_rw`, `ok_one_past_elem`, `ok_copy_out` | `bad_check_arrow_elem/cell`, `bad_check_copy_out_elem/cell` (`check`); `bad_oob_arrow`, `bad_oob_arrow_row`, `bad_one_past_elem_use` | 54 s |
| Aggregate and call stores, `take(*p)`, `return *p` | `pb2/b_ptr1_3.c` | `ok_aggregate_store`, `ok_call_store`, `ok_take`, `ok_return` | `bad_check_aggregate_store_other/cell/kept`, `bad_check_call_store`, `bad_check_call_store_kept`; `bad_post_take` (`postcondition`) | 28 s |
| flags of copies | `pb2/b_ptr1_4.c` | `ok_copy_gives_flags`, `ok_aggregate_gives_flags` | `bad_post_return` (`postcondition`); `bad_uninit_take`, `bad_uninit_copy_pq`, `bad_uninit_copy_other_elem`, `bad_uninit_aggregate_other_elem` | 18 s |
| `*p = t`, `*p = *q` | `pb2/b_ptr1_2.c` (split it: 283 s) | `ok_copy_in`, `ok_copy_pq_diff`, `ok_copy_pq_same`, `ok_copy_pq_unknown` | `bad_check_copy_in_other/kept`, `bad_check_copy_pq_diff/same/unknown`, `bad_uninit_copy_out` | — |
| calls with `&v[i]` | `pb/b_ptr2.c` (split it: 201 s; bound `two_r`'s sum) | `ok_set`, `ok_set_sym`, `ok_get`, `ok_two`, `ok_two_r_same/diff`, `ok_mix`, `ok_mixr`, `ok_mixm` | `bad_check_set_lost_*`, `bad_check_mix*_lost` (`check`); `bad_perm_two_same/unknown`, `bad_perm_mix_*`, `bad_perm_mixr`, `bad_perm_mixm`, `bad_perm_keep_read` (`permission`); `bad_lifetime_keep`; `bad_uninit_get`; `bad_post_get`, `bad_post_two_r` | — |
| whole values rejected | `pb/b_r_01` … `b_r_16`, `pm/m_01` … `m_22` | — | `rejected` at the line (tags in each `.out`) | < 1 s |
| cube invariants and measures | `pc_s/c_inv_cube_1.c` … `_4.c` | `ok_keeps`, `ok_inv_other_cube`, `ok_inv_ops`, `ok_measure`, `ok_measure_counts_down`, `ok_inv_ptr`, `ok_inv_row_decay` | 24 twins (`invariant-entry`, `invariant-preserved`, `out-of-bounds`, `uninitialized`, `termination`) | 8–25 s |
| shape (ii) invariants and measures | `pc_s/c_inv_wmat_1.c`, `_3.c`, `_5.c` (and `_2`, `_4` at 74 and 69 s) | `ok_keeps`, `ok_inv_two_mats`, `ok_inv_first`, `ok_inv_ops`, `ok_measure`, `ok_inv_ptr`, `ok_inv_arrow` | 30 twins | 24–39 s |
| loops | `pd_s/d_loops_1.c`, `pd2/d_loops_2b.c` | `ok_read_only`, `ok_written_scalar_inv_keeps` | `bad_check_written_cell/scalar/array/compound/in_cond/do/inner`, `bad_vacuity_in_body/after`, `bad_uninit_after_fill` | 20 s |
| reach by cell type | `pd_s/d_reach_1.c`, `_2.c` | `ok_int_write_keeps_bool`, `ok_bool_write_keeps_int`, `ok_reads_callee_keeps` | twelve `bad_check_by_*` (`check`) | 19 s |
| sequencing | `pe_s/e_seq_2.c`, `_4.c` (and `_1`, `_3` once the two expectations are fixed) | `ok_seq_two_mats`, `ok_seq_sym_distinct`, `ok_seq_cellptr`, `ok_seq_call_cell/struct`, `ok_seq_reads_calls`, `ok_seq_row_call`, `ok_seq_mat_call` | 22 `bad_unseq_*` (`unsequenced`) | 20 s |
| same cell | `pe_s/e_r_01` … `e_r_14` | — | `unsequenced_modification` (or `unsequenced`, `unsupported_expression`: see each `.out`) | < 10 s |
| question 392's family | `pe_s/e_392_1.c`, `_2.c` | `ok_atomed_beside`, `ok_pick`, `ok_pick_deep`, `ok_pick_sym`, `ok_ptr_member`, `ok_ptr_member_self` | `bad_unatomed_*`, `bad_check_pick*`, `bad_check_ptr_member*`, `bad_null_ptr_member`, `bad_uninit_ptr_member`, `bad_ptr_member_dangling*` | 12 s |
| cell types, cube | `pf_s/f_cube_types_1.c`, `_2.c` | `ok_bool_cube`, `ok_enum_cube`, `ok_enum_after_callee`, `ok_ptr_cube`, `ok_long_short_cubes` | 15 twins (`check`, `uninitialized`, `conversion`, `null-dereference`, `permission`) | 13 s |
| cell types, matrix member | `pf_s/f_wmat_types_1.c` … `_3.c` | `ok_bool`, `ok_enum`, `ok_enum_init`, `ok_enum_after_callee`, `ok_ptr`, `ok_ptr_after_callee_other`, `ok_mixed` | 16 twins | 17 s |
| pointer at an element or a structure | `pj_s/j_pick_1.c`, `_3.c` | `ok_pick_struct_two_arrays`, `ok_pick_cell_three` | `bad_check_pick_struct_two_arrays*`, `bad_check_pick_cell_three`, `bad_check_pick_in_loop` | 29 s |
| array beside matrix, copies | `pk/k4_both_zero.c`, `pn/n_15` … `n_18` | `ok_copy_in`, `ok_copy_out` | `bad_check_copy_in`, `bad_check_copy_in_kept`, `bad_check_copy_out` | 53–77 s |
| nested structure beside a matrix | `pn/n_13`, `n_14`; `pi1/i_nested_1` … `_4`, `_9` … `_11` | `ok_inv_nested_zero`, `ok_nested`, `ok_seq_nested` | `bad_inv_nested_zero` (`invariant-entry`), `bad_check_nested`, `bad_uninit_nested`, `bad_vacuity_nested`, `bad_lifetime_nested`, `bad_seq_nested` | 10–73 s |
| markers | `pn/n_02`, `n_03`; rejections `n_01`, `n_04`, `n_05`, `n_08`, `n_10`, `n_11`, `n_12` | `ok_row_must_init`, `ok_cell_must_init` | `bad_uninit_other_row/elem/scalar/cell`; the rejections' tags in each `.out` | 8 s |
| forms not built | `pg/g_01` … `g_18`, `g_20` … `g_22`, `g_28`, `g_29`; `pb/b_r_18` … `b_r_35` | `g_23`, `g_25`, `g_26`, `g_27` (positives with twins) | `rejected` at the line | < 21 s |
| initializer order | `pi_s/i_init_order.c`, `_2.c`, `_3.c` | verified in C++ | `unsequenced_calls` in C | 12 s |
