# Audit round E2a — snapshot a6ee8d717f65abb6c8ca84f26c45c4da77f72b06 (refs/tmp/e1e2d-e-j3b), diff against 277f58f09760

**Verdict.** No wrong program verified in any probe (1,658 verification runs over 835 probe files, both modes; no timeout), and there is no blocking soundness finding. Question 348 holds for a matrix member at all six positions, and I found no seventh route. The first round's fixes hold. **This tree cannot be committed as it stands**, for three reasons that are not soundness: accepted programs end in exit 3 (finding 1), five of the snapshot's own test files fail and `check.sh`'s lint step fails on the self-test output (finding 2). The added `src/vir` and `src/backend` lines hold no `inhale`, `assume` or `axiom` (grep of both diffs' added lines: nothing), and none of the 644 kept `.vpr` files (530 probes, 114 of the snapshot's tests) holds one.

Paths are relative to `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2d-audit/` unless absolute. Probe names (`m02`, `t06b`, …) are files in the probe directory named at the end. `struct U` is `struct U { int n; int m[2][3]; };` throughout.

## Findings

**1. should fix (the tree cannot be committed with it) — a structure with a matrix member under any atom ends in an internal error, exit 3.** `src/vir/check.cpp:472` accepts a matrix member for every structure type, with no refusal where an atom names the structure; the lowering stops at `src/vir/lower.cpp:8592` ("a matrix member reached a walk of the array parts of a structure that has no second index for it") and `:2781` ("a range over structures or arrays reached a site that names one field for it"). The encoder does not reject them. Fail closed (no Viper, "the program was not checked"), both modes, ten probes:
```c
void f(struct U *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->n = 5; }                 /* m02b; m02 writes p->m[1][2] */
void f(struct U *p) CERASTES_REQUIRES(cerastes_owns(p->m)) CERASTES_ENSURES(cerastes_owns(p->m)) { p->m[1][2] = 5; }       /* m03 */
int f(struct U *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p)) { return p->m[0][0]; }    /* m04 */
void h(struct U *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p));
int g(void) { struct U u = {9, {{1, 2, 3}, {4, 5, 6}}}; h(&u); return 0; }                                                  /* m09: the :2781 text */
struct V { struct U u; int k; };
int f(struct V *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p)) { return p->k; }            /* q60 */
int f(struct V *p) CERASTES_REQUIRES(cerastes_owns(p->u)) CERASTES_ENSURES(r, cerastes_owns(p->u)) { return p->u.n; }      /* q61 */
int f(struct V *p) CERASTES_REQUIRES(cerastes_reads(p->u.m)) CERASTES_ENSURES(r, cerastes_reads(p->u.m)) { return p->u.m[0][0]; } /* q62 */
int f(struct U *p) CERASTES_REQUIRES(cerastes_owns(p->n) && cerastes_owns(p->m)) CERASTES_ENSURES(r, cerastes_owns(p->n) && cerastes_owns(p->m)) { return 0; } /* q64 */
```
The briefing lists "a matrix member under `owns(*p)`" as refused or rejected; it is neither. Until the sub-step lands, `check.cpp` needs a refusal (or the encoder a rejection) for an atom on such a structure, on its matrix member, or on a nested structure that holds one. Everything else on the "not in this snapshot" list stops at exit 2: a matrix member of a global or `static` structure (m07, m07b, m08, q65, q66: `check.cpp`), its contract read (q63: `check.cpp`), a global or member matrix passed whole (m11, m12: `check.cpp`), `v[i].a[j]` in every storage and the element copy (w01–w12, w15: `check.cpp`), depth 3 (m14, v32–v39, y33, y34: encoder), structure values of depth 2 or more (v01–v22, v31, m22, m23, b20: encoder), a matrix of structures as a type (y27, y28: encoder).

**2. should fix (the full check cannot pass on this tree).**
- (a) `scripts/run_tests.py` over the 71 test and doc-example files the part adds or changes (audit lane): 230 runs passed, 9 failed, in five files.
  - `tests/memory/matrix_global.c` [c++20]: front-end warning #550-D, "variable `i`/`j` was set but never used", lines 28 and 29.
  - `tests/memory/matrix_sizeof.c` [both]: #550-D on `m`, line 21.
  - `tests/memory/negative/matrix_global_wrong.c` [both]: #550-D on `g`, line 9.
  - `tests/memory/negative/matrix_return_local_address.c` [both]: six unlisted front-end warnings (`returning_ptr_to_local_variable` at L17, L23, L41, L47, L54; `expr_has_no_effect` at L41).
  - `tests/memory/negative/matrix_return_local_ok_use.c` [both]: `lifetime` is at L17, not L18, and an unlisted `null-dereference` at L18.
- (b) `scripts/check.sh:115` lints the self-test output. On this tree that is **114 problems in 2979 files**, all in the 17 `e1e2e_mmember_*` cases (95 "`forall` outside the shapes", 19 "`old[label]` outside item 8's loop conjuncts"): the lint has a rule for `alloc_struct_<T>` with a matrix member and none for the scope exit, the loop rows or the kept rows over such a member. test-mutator report 8 says so; the consequence for the check is not stated there.
- (c) `scripts/check.sh:104` still has `VIR_CASES_MIN=2814`; the self-test writes 2979.

**3. should fix — rules of this diff with no C-level test** (invariant 2). E1's finding-4 tests are all in the tree and pass in both modes (`matrix_lent_back.c` and its two twins, `array_rows_alias_reads.c` and `_overlap`, `matrix_decl_called.c` and its two twins, `matrix_address_first_index.c`, the `array_rows_param_wf` pair, the four `forall`/`pure` beside files). What remains:
- **A local structure with a matrix member** (accepted since 3b-1: allocation, initializers with the zero fill, `u.m[i][j]`, scope exit, loops, sequencing): no test at all in the tree; 17 self-test cases.
- **Loops:** the only three files with a loop over a matrix (`matrix_loop.c`, its wrong twin, the tutorial example) use a local matrix and read no cell in an invariant. No C-level test for: a loop over a row parameter's range; over a global matrix in `main` or under `owns(g)`; over a `static` local matrix; an invariant or measure read `m[e][e2]`, `a[e][e2]`, `g[e][e2]` with its bound rows; reach (a store by name, a store through a pointer, an owning callee lose values; a reading callee keeps them).
- **The loop's entry and back-edge rows of a two-binder place** are pinned by nothing, test or self-test case (see "Loops" below). Probes la1–la6 show the rows work.
- **The 348 pin for a matrix member** (`tests/memory/negative/matrix_member_reject_positions.c`, test-mutator report 8) is not in the tree.
- **The read-through fix of `detect_array_address_test`** (`src/backend/encode.cpp:2494-2511`: both modes, and a row): `tests/memory/negative/matrix_row_null_test.c` has four rows, all a local `m[0]` compared with a null constant. No row for a constant index on a global or `static` matrix (`if (g[1])`, `g[1] && c`, a `check`, an invariant, C++'s `check`), although record item 5 says "Pinned per form".
- **The open type gate:** `matrix_sizeof.c` and its two twins cover type operands. No test declares an object through a typedef of a matrix or of an array of structures (local, global, member, parameter), which this diff newly accepts (`aggregate_elements_ok`, `src/backend/encode.cpp:1083`; y04–y09, y22–y25 verify and their wrong twins fail).

**4. should fix — four page statements are false of this build.**
- `doc/modules/ROOT/pages/overview.adoc:101`: arrays of arrays are named among what is rejected.
- `doc/modules/ROOT/pages/verifying.adoc:1286`: "arrays of arrays are not supported yet".
- `doc/modules/ROOT/pages/verifying.adoc:1325-1327`: arrays of arrays and of structures in a type (`sizeof(struct point[3])`, a typedef) are said to be rejected; y01, y22 and `tests/memory/matrix_sizeof.c` verify them.
- `doc/modules/ROOT/pages/memory.adoc:2287-2288`: the not-supported list still has "arrays of arrays (`int m[2][3]`, `sizeof(int[2][3])`), an array of structures named through a `typedef` or as a type".
The new sections themselves hold (below). They speak of a local matrix only: global and `static` matrices and a matrix member of a local structure are accepted and not described.

**5. should fix (lint) — a one-binder row over the slots of a global matrix's block is admitted, in a contract and in a loop invariant.** The row reads the matrix flat (the row's slot `loc(GB_g(), k)` as a cell). `scripts/lint_viper.py:6176-6177` (`array_global_counts` counts every block whose group starts with length facts) and the matrix group's entry in `arows` at `:1737`. On the real fixture `scripts/testdata/part_e/real_gmat_owns_callee.vpr`, each of these in place of a two-binder row leaves the file clean:
```
requires forall k: Int :: { loc(GB_gm__0(), k) } ((0 <= k) && (k < 2)) ==> acc(loc(GB_gm__0(), k).v_int)          (F1; .d_int F2; the flag F3; in an ensures F4; with amt_0 F7; a kept flag in an ensures F9)
requires forall k: Int :: { loc(GB_gm__0(), k) } ((0 <= k) && (k < 2)) ==> acc(loc(GB_gm__0(), k).v_bool)         (F6: another field)
invariant forall k: Int :: { loc(block_of(ga_gm__0), k) } ((0 <= k) && (k < 2)) ==> acc(loc(block_of(ga_gm__0), k).v_int)   (H1, real_gmat_loop_main_reads.vpr)
```
Only the count is tied (N = 3 is refused, F5). The rule is older: the base commit's lint (`git show 42880a1:scripts/lint_viper.py`, run from a scratch root) admits the same row over an array-of-structures global and an untied field on a one-dimensional global (Z1–Z3), and already drew no problem at that line of the matrix fixture. What this diff changes is that a file with a matrix global can now be clean as a whole. No lowering path I read emits such a row. The two-binder rules are tied as the briefing asks: see "The lint" below.

**6. should fix, or amend the paragraph — the type gate is open for one type whose objects are still refused.** `src/backend/encode.cpp:1026` (`array_type_reason` reads `array_vtype(type, true, true)`). `sizeof(struct W[2])` and `typedef struct W wv[2]; sizeof(wv)` with `struct W { int a[3]; int n; }` verify (w13, w14, y01), while every object of that type stops at `check.cpp` (w01–w12). Record item 13, "A type with no object behind it", says the encoder opens these positions only in the build in which the lowering gives such objects their rows. The value is right (y01: 32; y02: 33 fails). The other open types have their objects in this build.

**7. note — the record says "built" of things this tree refuses.** Item 13: the contract reads `p->m[e][e2]`, `gt.m[e][e2]`, `r->m[e][e2]` "built with the third slice" (q63: refused); `v[i].a[j]` as a global, a `static` local and a member, depth 3 through a member and a depth-3 row parameter "built with a pair each" (gated or refused). Item 5: "Pinned per form" (finding 3). Item 1's table: depth 3 "built in Part E". True only when the later sub-steps land; the commit's record must match the commit's tree. I found no place where the code contradicts a dated paragraph of items 12 and 13 other than finding 6.

**8. note — one more accepted shape whose Viper the lint refuses.** A global matrix of pointers to structures with an unknown value (C++ external linkage; g14h: `S *tab[1][2] = {{&s, 0}};`): the group rule does not know the `WF` of a `ptr_struct` cell (`_block_type_range`). No test holds it. All other lint problems over my 530 kept files are the matrix-member shapes of finding 2 (b).

**9. note — three row forms the sweep did not generate are accepted, like their one-dimensional forms on the same build.** `(c ? m[1] : m[0]) != 0` (n12), `(int *)m[1] != 0` (n14), `m[0] == m[1]` (n04). `(c ? a : b) != 0`, `(int *)a != 0` and `a == b` of arrays verify too (x01–x03). Sound (x05: `check(m[0] == m[1])` fails). Record item 5 says a row is under the rule "in every form"; either the predicate looks through a cast and a `?:`, or the sentence is narrowed.

**10. note — message texts.**
- In C a constant-index access to a global or `static` matrix prints as `(&g[1][0])[0]` in `unsequenced` rows (s03, s04, s16, e03); C++ prints `g[1][0]`.
- A null test of a row parameter's row in a `requires`, an `ensures` or a measure prints `of "?"` (n50, n52, n55); in an invariant it prints `"a"`.
- la5: a callee keeps `u.m[1]` inside a loop and the back-edge row names `u.n` (the place that carries the root's liveness).
- p10: a first index outside a row parameter's range gives three errors on one line (first index, second index, permission).

## The round's list, by item

**Loops.**
- *Emitted text* (kept Viper of 11 loop programs: local matrix, row range, global in `main` and held, matrix member): every permission, flag, range and kept row of a matrix place or a range over rows has both bound variables; no one-binder row over row slots; one liveness conjunct per root per loop (two roots give two, the parameter's under a distinctness guard: l10, qq22).
- *Reach, each with its control:* a store by name (l02 fails, l02b keeps), a store through `int *p = m[1]` and through a cell pointer (l03, l03b fail), an owning callee over rows and over one row (l04, l05 fail), a reading callee (l04b, l05b keep). The same for a row parameter (l09, l09c, l09d fail; l09b, l09e keep), a global in `main` (l11, l11c, l11d, l11e fail), a held global (l12 fails, l12b verifies with its invariant), a `static` local (l13 fails, l13b keeps) and a matrix member (m19, m20, m21 fail; m19b keeps). A store to a local matrix by name leaves a global's and a parameter's values kept (l11g, l10), which is right: they cannot be one object.
- *Invariant reads:* `m[0][i + 1]`, `m[i][0]` with `i <= 2`, `m[0][3 + i]` are `out-of-bounds` on the right index (l06b–l06d); an unwritten cell is `uninitialized` (l06e); a written cell breaks its invariant (l06f). For a row parameter, `a[0][3]` and `a[i][0]` with `i == n` are `permission` "which this loop does not hold" (l07c, l07d): the second index is tested against the row. Without an atom, and for a global in a function that holds nothing, the read is `permission` (l07f, l12d). After the range is given away, the loop's entry row fails (l07e, below). Nested loops with both indexes symbolic verify and their twins fail (l14, l14b, l14c). A measure may read a cell (l15, l15b).
- *The mutation the briefing asks for.* I removed each automatic line of every two-binder place from the kept Viper of `tests/memory/matrix_loop.c` and of ten positive self-test cases (259 mutants through Silicon, beside 11 baselines). Without the line a positive fails for: each `acc` conjunct (value and flag), the liveness conjunct and the kept flag, for every place kind; the kept value for a local matrix, a row range, a global in `main` and a matrix member; the type range for a local matrix, a row range and a held global. **The type-range conjunct of a global's place in `main` and of a matrix member's place is pinned by no positive** (every case still verifies without it). **Every marked `assert` row (entry, back edge, scope exit) can be removed and the positive still verifies**, as expected of attribution rows; and no must-fail test or self-test case expects `permission` at a loop's entry or back edge for such a place (`grep` of `selftest_cases37.inc` and of the tests for the rows' texts: nothing). A dropped row would show as exit 3, not as a proof.
  ```c
  void consume(int a[][3], int n) CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0);
  int f(int a[][3], int n) CERASTES_REQUIRES(cerastes_owns_range(a, n) && 1 <= n && n <= 100)
  { consume(a, n); int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && a[0][0] <= 2147483647) CERASTES_DECREASES(n - i)
    while (i < n) { i = i + 1; } return 0; }
  /* l07e: permission: this loop begins without the permission to every cell of every row of `a[0..n)` */
  /* la1 (local m, consume(m, 2) before the loop): the same row for `m`.  la2, la3, la4, la6 (consume inside the body, for a local, a row
     parameter, a global in main, one row): "an iteration of this loop ends without the permission to ... that it began with" */
  ```

**The tie (question 367).** Right in every probe, both modes.
- Under `reads_range` the `ensures` may use the `requires`' fact (t01); under `owns_range` it may not, with or without a write (t02, t02b: `division-by-zero`).
- The key holds both indexes: `a[0][1]` against `a[1][0]`, `a[1][1]`, `a[0][0]` all fail (t03); `a[i][0]` against `a[i][1]`, `a[i][j]` against `a[j][i]`, `a[i + 1][0]` against `a[1 + i][0]` fail (t08b–t08d). A parameter the body changes is its entry value in the `ensures` (t08 verifies). An index that reads memory is rejected (t08e–t08g).
- Two ranges: `reads_range(a) && owns_range(b)` ties `a` only (t05 verifies, t05b fails); two `reads` ranges do not tie across each other (t05c). A caller that passes a cell or a row of the matrix beside it to an owning parameter is `permission` at the call (t05e, t05f).
- A guard: `(c == 0 || reads_range(a, 2))` ties under the guard (t04); the read outside the guard is `permission` (t04c); the `owns` form fails (t04d). Reads and owns on one parameter, and a mix across `requires` and `ensures`, are rejected (t04b, t07, t07b).
- A global: `reads(g)` ties (t06b), `owns(g)` with a write does not (t06), other cells do not (t06c), another global or a parameter under `owns` does not (t06d–t06f); `f(&g[0][1])` beside `reads(g)` is `permission` at the call (t06g). `main` cannot have a `requires`, and its `ensures` cannot read `g` (t11, t11b).
  ```c
  static int g[2][3] = {{1, 2, 3}, {4, 5, 6}};
  int f(void) CERASTES_REQUIRES(cerastes_owns(g) && g[0][0] != 0) CERASTES_ENSURES(r, cerastes_owns(g) && (r == 0 || r == 10 / g[0][0]))
  { g[0][0] = 0; return 0; }                                   /* t06: division-by-zero; with cerastes_reads(g) and no write: verified (t06b) */
  ```
- By reading (`src/vir/lower.cpp:28754-28778`): the row branch requires a `ReadsRange` site of the same key, an empty path and a contract row; the fact is `guard_r && guard_e && cover ==> post == pre` with `cover` from `range_covers_cell` (the cell's slot in the range, its column in `[0, M)`, equality with the receiver). No new shape of assumed fact.

**Trusted text.**
- *`program_start`'s row group* (read in the kept Viper of g02, g09, g10, g13, g15b, g16c): each (receiver, field) once; listed cells, then one quantifier from where the row's list ends, then one two-binder quantifier from the first row the list does not reach; an unknown value is the type's range (or `WF`) alone; liveness once.
- *By probes, each with a wrong twin and a false `check` straight after:* a full list, `{{1,2,3},{4}}` in a 3×3 (one wrong claim per region: g02a–g02d), `{{0}}`, `{0}` (C only; C++ rejects it by question 304), `{}`, `{{}, {7}}`, no initializer, `bool`, an enumeration, pointers with addresses of other globals. A flat list, a designator, a string and a partly elided list are rejected (g06, i01–i05, i16, i17). A constant that does not fit is a `conversion` error (i06–i08).
- *Linkage:* C external with an initializer is known, a tentative definition and C++ external linkage are unknown, an unnamed namespace is known, `extern "C"` and a named namespace are unknown (g08, g08b, g15, k05–k05c). Escape per cell: `int *g[2][2] = {{0, 0}, {0, &k}};` in C++ makes `k` unknown and leaves `h` known, and the reverse (g13, g13b). The other direction is rejected at the declaration (`int *gp = g[1];`, `&g[1][1]`, a structure or an array that holds a row: g14–g14f, x09). A `static` local's entry value is unknown outside `main` (g16).
- *Never read flat:* `int *p = g[0]; p[3]` and `&m[0][0]` then `p[4]` are `out-of-bounds` (g17c, e16); negative indexes fail on the right index (e13, e14); contract reads `g[0][3]` and `g[i][0]` with `i <= 2` are `permission` (g19, g19b).
- *`alloc_struct_<T>` with matrix members* (b13's `alloc_struct_1_Y`: two `int` matrices, a `bool` 1×2 matrix, an array and a scalar): per matrix member its length, the row-length quantifier, three two-binder rows over the member's own counts; each (receiver, field) once; liveness once. Not vacuous (m01c, b15–b24 with their first halves rerun alone).
- *The binder rule:* a matrix of `struct U *` as a row parameter, `struct U **` under `reads_range`, a range over a structure with a `struct U *` member and a global array of `struct U *` carried by a loop all emit the row-length quantifier with `k1` under the outer `k` (and under `k, j`), and Silicon takes them (b04–b06, b12; no "duplicate identifier", no exit 3).
- *Scope exits:* fall-through, `return`, `break`, `continue` and `goto` with a kept row or cell are `lifetime` (m28, k06, k06b, k06c); lent and given back verifies (k06d); a pointer kept past the block is `permission` (m17, m17b).

**Sequencing for the new storages** (nothing stands behind these rows, so I ran each overlap with a control). Global: s01–s05d, s12–s16. `static` local: s06, s11. Member: s08–s09f, e01, e02. Through two pointers to one structure: d18–d22. Every overlap is `unsequenced` or `unsequenced_modification`; every control verifies with the right value.
```c
int z(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p[0] == 9 && r == 0) { (void)n; p[0] = 9; return 0; }
int main(void) { int x = z(g[1], 3) + g[1][0]; (void)x; return 0; }      /* s03: unsequenced; z(g[0], 3) + g[1][0] verifies with x == 4 (s03b) */
int f(int i, int k) CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= k && k < 2)
{ struct U u = {9, {{1, 2, 3}, {4, 5, 6}}}; struct U *p = &u; u.m[i][0] = p->m[k][0]++; return 0; }   /* s08d: unsequenced */
```

**A matrix member through a pointer.** `struct U *p = &u; p->m[i][j]` is accepted in code and is right: values (m05, m05b), both bounds (m06, m06b), a null or dangling `p` under `p->m[1]`, `&p->m[1][2]` and `z(p->m[1], 3)` is `null-dereference` or `lifetime` (d01–d12, the same rows as `p->a` of an array member: d13–d17). So `named_local_row` being true for every `MemberAddr` base skips no row that the base's `p->a[i]` has.

**The two gates.** No route past the closed constants (`src/backend/encode.cpp:10315-10316`).
- Depth 3: a local, a parameter, a typedef, `typeof(m) n[2]`, `sizeof`, a member, an array of `struct U`, a member array of `struct U`, `mat *a`, `mat m[2]` (m14, v32–v39, y33, y34).
- Structure values: a by-value parameter and result of a declaration without a body, an argument, `return u;`, both copies, `*p = *q`, an initializer from an object, a compound literal and its member, a member of a larger structure copied whole in both directions, `?:`, an assignment and a comma as values, a structure in another's initializer list (v01–v22, v31; the last four by older rules).
- The open type gate: sizes and alignments are right and wrong claims fail (y01–y03, y36, y37, y43, y44, p04c–p04e). A wrapped bound is a `conversion` error at the bound in a typedef, an object, `sizeof`, `_Alignof` and a static assertion, for the inner and the outer bound and for an array of structures (y10–y17, y26, k04). A `const` matrix through a typedef, `const mat m`, a matrix of structures, and `jmp_buf b[2]` are rejected (y27–y31, y35). Typedef'd objects behave as the plain ones (y04–y09, y22–y25, y32, y38–y42).

**Question 348 for a matrix member: holds; no seventh route found.**
- Reproduced edg-backend report 12's table on this build: `m348.c` gives 20 encoder rows that name question 348, on the same lines, in both modes; `m348b.c` gives 5.
- My routes (q01–q66, qq01–qq12), each rejected by the encoder at its line: a typedef of the structure, `sizeof *p`, a nested `struct V { struct U u; int k; }`, `calloc(1, …)`, `vlibc_malloc`, `vlibc_calloc`, `cerastes_owns_vlibc_block`, C++ with a C cast; `owning` and `ref_to_uninit` members beside a matrix member or a nested one, an `owning` member, parameter, result, global and local that points at `U`, `V` or the typedef; `ref_to_uninit` and `must_init` parameters and a marked local; heap-read places `owns(*p->q)`, `owns(p->q->n)`, `owns(p->q->m)`, `p->q->m[1][2]`, through a pointer global too; partnerless `ensures` atoms on a parameter and on a result that is called (`owns(*r)`, `owns(r->m)`, `reads(*r)`, `owns(r->u)`); written `owns(*p)`, `owns(p->m)`, `reads(*p)`, `owns(p->u)` in a loop invariant. A matrix on the heap is rejected too (q55–q58).
- **For the orchestrator to rule on** (accepted, and right in the probes): atoms on a SCALAR member of such a structure. `owns(p->n)` in a contract (m03b verifies, m03c fails), written in a loop invariant (q49; the record says so), partnerless on a result (qq03: `ensures(r, cerastes_owns(r->n))`, called), and on a result with a partner (qq08). Item 15's last clause names the structure and its array member, not its scalar cells.
- A declaration without a body that the unit never calls is not read (q39–q43 verify with nothing emitted), as the record says.

**The first round's fixes.**
- Finding 1: 30 return forms (r01–r30). Rejected (`return_local_address`): `m[1]`, `&m[1][2]`, `1[m]`, a parenthesised, cast, comma and `?:` form, `&m[c][0]`, `&*m[1]`, `&2[m[1]]`, `u.m[1]`, `&u.m[1][2]`, `v[1].a`, `&v[1].a[1]`, an arm of a `?:` beside a global's row. `*m` is rejected by an older rule. Accepted, as on the base: a `static` or global matrix's row, a row parameter's row, and a pointer variable (`int *p = m[1]; return p;`, `struct U *p = &u; return p->m[1];`); the caller's use then fails (r41).
- Rows tested for null: 41 forms beyond the sweep (n01–n35, n50–n55), over a local, a global, a `static` local, a member, a member through a pointer and a row parameter, in code, `check`, `requires`, `ensures`, an invariant and a measure. All rejected but the three of finding 9 and two that are no null test of a row (n03: a pointer compared with a row; n11: a pointer variable tested). The session's sweep reruns as reported: 166 files × 2 modes, 332 rejections.
- Finding 2: the four tests of the `forall` and `pure` forms pass, and the Viper of all 114 test runs is lint-clean.

**The lint.** Diff read in full.
- *Tied to the group's own counts, receiver and field:* 46 mutants of the two-binder rules are all refused, each at its own line or by its rule's message. Contract rows over `GB_g()`: another M or N in the length facts, a guard on them, fewer rows, more or fewer columns, member 1, three binders, a value fact, a narrower range, `old` in a `requires`, amounts `write / 2` and `amt_0 + amt_0`. `program_start`'s group: a doubled permission, a row rest one cell late, early, over another row or not zero, a doubled or misplaced listed cell, no length facts, no liveness, wrong M, an extra rows rest, a negated flag. An unknown value: a narrower range on either side, a listed cell before it, a value in its place, a range from row 1. So the new group does not reuse `leaf_value`'s laxity (question 369). The place `ga := loc(GB_g(), 0)`: bound twice, bound to slot 1, another N, M or field, an unlabelled `old`, an amount `write / 2`, a bare range in an invariant, an `exhale`. `matrix_member_rows`: another count, column count, field, a doubled row, a true flag, a value fact.
- *Admitted and worth knowing:* the one-binder rows of finding 5; a doubled field in a contract (`acc(F.d_int)` twice and no `v_int`, A5), since contract rows are judged one by one. Removing the length-facts row from a contract (A12) I could not judge: the deletion shifts the map.
- *No amount, guard or kept-flag rule was loosened.* `ROW_KINDS` is tightened: a bare type range is no longer a loop invariant's row. The two `old[label]` lines that stopped being refused pass through `index_row_problem`'s unchanged kept-row tests, with the place's N, M and field checked first (`scripts/lint_viper.py:5246-5256`).
- *"Another block"* I judged by reading (`gb_matrix_row_problem` returns a reason for a block that is no matrix of `program_start`), not by a mutant.

**The pages.** The new text holds: `{}` zeroes (p01), a flat list is rejected (p02), the three spellings and the typedef'd ones, the measure and `cerastes_old` reads (p03, t09), the `sizeof` rules (p04–p04e, p06), a row as a range's base and a quantifier over a row are rejected (p05, p08), the alias message and its disjoint form, `&m[i]` is `unsupported_type` in every storage and `&u.m` keeps `unsupported_expression` (p09). The tutorial's sentence is exact: the example with `while (j <= 3)` gives one error, `out-of-bounds: reads `m[i][j]`, whose second index may be outside `m[i]`` (p07). The false statements are in the older text (finding 4).

## Reproduced and not reproduced

**Reproduced** (audit lane, HEAD a6ee8d717, `git status --short` empty before and after):
- The self-test: 2979 lowering cases, 487 rejection cases, 0 problems.
- edg-backend report 12: the 348 table, and the second round of the row truth-test sweep.
- edg-backend report 11: a local structure with a matrix member behaves as its `b1` probes say; a global and a member matrix passed whole stop at `check.cpp`.
- edg-backend reports 9 and 10: the return forms, the row null comparison, the `forall`/`pure` forms, the WF pair.
- il-analyst report 3: the emitted `program_start` group; the tie's behaviour; one liveness conjunct per root.
- test-mutator report 8: no lint rule for the 3b-1 shapes (114 problems); the real fixtures clean on the Mac with `python3 -B`.
- The snapshot's tests: 230 passed, 9 failed.

**Not reproduced:**
- `vprdiff` neutrality (7104 identical), the regeneration counts, `rejections.py`'s records.
- `scripts/test_lint_viper.py` (1228 tests) and the test-mutator's weakenings; the lists `tm4/lint-partE-gone-3a.txt` and `lint-smoke-gone-3a.txt`/`-3b1.txt` (not classified, not rerun).
- The il-analyst's source mutations (I mutated the Viper, not the source).
- Native compiles, the Mac whole-tree compile, `format.sh --check`, every timing claim.
- `scripts/check.sh` as a whole: I ran its self-test, the tests of this part and its lint step, separately.
- The passing half of two two-check one-line probes (x08, e21): not rerun alone, and I rely on neither.

## Probes

- **Local directory (outside the repository):** `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/5906ab7b-15c3-4349-a714-1eb6ac7f87d6/scratchpad/E2a/`. It holds `p/` (835 sources: 667 mine, 166 the session's `rt/one` files as `rt1_*`, 2 as `c348_*`), `run.sh`, `cls.sh`, `mut.sh`, `OUTCOMES.txt` (one line per run), the raw `out-*.txt`, the three diffs, and `lint/` (the fixtures, `lm.py`, `lm2.py`, `lm3.py`, 72 lint mutants, `base_root/` with the base commit's lint).
- **In the audit lane:** `build/audit-E2a/` (sources, `.vpr`, `.map`, `.out`; `vir/` the self-test output; `mut1/`, `mut2/` the Viper mutants and baselines; `tv/` the tests' Viper; `tests.out`, `lintall.out`, `lint-vir.out`).
- **Count:** 1,658 runs: 283 verified, 495 with verification errors, 860 rejected, 20 exit 3 (finding 1's ten programs in two modes). No timeout.
- **Probes that are not checks** (their own flaws): m18, m25, m25b, m27, k01d, z03, l11b, l16, l16b, the first versions of l07c–l07f, l12d and t04, and the C++ halves of q01–q08 (no cast on `malloc`). One-line probes with two checks show only that one check fails; where I rely on the first half I reran it alone (b03a, b15a–b24a, i10a, i11a, i18a, e07a, y08a, y23a).
- **What I wrote:** in the audit lane, `build/audit-E2a/**` and `run_tests.py`'s usual output under `build/`. Nothing in any repository checkout; the lint was run on the Mac with `python3 -B` on copies in the scratchpad.

## What I read

**In full:**
- The briefing; the first round's report; plan sections 1, 6 and 7.
- Record 0064: the header, the terms, items 1–3, 5–13, item 15's last clause, item 17. Record 0063 items 9, 10, 13 and 14 (item 13 after the probes). Record 0041 items 3 and 5.
- The session's reports: il-analyst report 3 and the state file; edg-backend reports 9, 10, 11, 12; test-mutator reports 6, 7, 8; il-analyst report 2 (after the probes).
- The three diffs the briefing names: `src/vir` (`check.cpp`, `lower.cpp`, `vir.cpp`, `vir.h`), `src/backend/encode.cpp`, `scripts/lint_viper.py`. The doc diff.
- Around the diff, in the source: `row_base`, `named_local_row` and every caller; `elem_addr` whole; `named_local_elem`, `address_or_null`; the Sequencer's `elem_key` and `object_of`; `leaf_in_range`, `cell_outside`, `atoms_disjoint`, `leaf_ranges_disjoint`, `leaf_meets`, `range_covers_cell`; `row_leaf`, `row_perm`, `range_leaves`, `length_binder`, `range_perm`, `range_quant`, `in_range`; `range_row_amount`; the facts loop of `f__wf`; the lint's `index_row_problem` and `array_global_counts`.

**Judged by probes only, or not read:**
- `src/viper/selftest_cases37.inc`: names, and a grep of the loop cases' expectations. `selftest.cpp` and cases 34 and 35: their diff only.
- `scripts/test_lint_viper.py`'s diff and the fixtures beyond the six I mutated.
- The unchanged bodies of `loop`, `loop_places`, `range_places`, `contract_read`, `call_atoms`, `atom_returns`, `struct_lens`, `alloc_struct_method` and the scope exit beyond their hunks; `encode.cpp` outside its hunks.
- Record 0064 items 4, 14, 16, 18, 19 and item 15 but for its last clause; `internal/encoding.md`; the il-inventory; the handoff.
- The tests' texts beyond those I ran through the harness.
