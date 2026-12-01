# Audit round E1 — snapshot 277f58f097600a88fdd0a58f2dd13e4d46237c9d (refs/tmp/e1e2d-e-j2), diff against 42880a1

**Verdict.** No wrong program verified in any probe with a verdict, and there is no blocking finding. One accepted-but-ill-framed program ends in exit 3 (finding 2). Every construct the encoder accepts and the lowering does not yet lower ended at check.cpp's refusal (exit 2), never an exit 3 and never Viper. The added `src/` lines hold no `inhale`, `assume` or `axiom` (grep of the four diffs: only `decreases_assumed` on the two new tagged trusted methods and two comments).

Paths below are relative to `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2d-audit/` unless absolute.

## Findings

**1. should fix — `return m[i];` and `return &m[i][j];` of a local matrix verify.** `src/backend/encode.cpp:24353` (`returned_local_address`, unchanged by the diff) and its use at `:24546-24548`.
- Probes c01, c02, l07, l08 verify in both modes:
  ```c
  int *f(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; return m[1]; }      /* c01: verified */
  int *f(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; return &m[1][2]; }  /* c02: verified */
  ```
- On the frozen base binaries, `int a[3]; return a;` and `return &a[1];` are rejected (`return_local_address`, decision 0039 item 6); probe l12 shows the same on the snapshot.
- Apple clang and gcc-16 both warn by default on c01 and c02 (`-Wreturn-stack-address`, `-Wreturn-local-addr`), run natively on the Mac.
- Why should-fix and not blocking: the function alone has no undefined behaviour, and a caller cannot use the pointer. l09 (`int *p = g(); return *p;`) and l10 (`p == q`) fail `lifetime`; l11 (`CHECK(p != 0)`) fails `check`. It is a rejection the record has that the new shapes escape.
- `return c ? m[1] : q;` (d24) is a `lifetime` error. `int *p = m[1]; return p;` (d25) verifies; I did not run its one-dimensional form on the base.

**2. should fix — a `pure` application or a quantifier beside a range over rows has no row skip.** `src/vir/lower.cpp:26680` (`apply_frame`: `if (site_pointee(s).is_struct())`) and `:10610` (`contract_read`'s binder test). This is audit C1's findings 2 and 3 again, for rows. Fail closed.
- (a) Exit 3 in both modes ("Silicon reported application.precondition … which the position map does not explain"), where a `permission` error is owed:
  ```c
  CERASTES_PURE int get(int *p) CERASTES_REQUIRES(cerastes_reads(*p)) { return *p; }
  int f([[maybe_unused]] int a[][3], [[maybe_unused]] int *q) CERASTES_REQUIRES(cerastes_owns_range(a, 2) && get(q) == 0) CERASTES_ENSURES(r, cerastes_owns_range(a, 2)) { return 0; }   /* j79 */
  ```
  The framed form (j78, with `cerastes_reads(*q)`) verifies.
- (b) A `cerastes_forall` beside a range over rows gives the right outcome but Viper the lint refuses. Of 547 kept probe outputs, 539 are lint-clean; the 18 problems are all in j76, j77, j81 and j87 ("`forall` outside decision 0061 item 11: the body holds a computed `loc` term over a binder"). No test holds the shape, so the check would not show it.
  ```c
  CERASTES_PURE bool z(int i, int *p) { return i < 0 || i >= 3 || p[i] == 0; }
  int f(int a[][3], int *q) CERASTES_REQUIRES(cerastes_owns_range(a, 2) && cerastes_reads_range(q, 3) && cerastes_forall(z, q)) CERASTES_ENSURES(r, cerastes_owns_range(a, 2) && cerastes_reads_range(q, 3) && r == 0) { a[1][1] = 5; a[0][0] = 5; return q[1]; }   /* j76: verified, lint refuses */
  ```
  j81 (framed only by `reads_range(a, 2)`) and j77 are `permission` errors; j82 and j87 verify; j83 is a `precondition` error.
- `il-analyst-state.md` lists this as planned after il26. The session worktree's `apply_frame` already has `agg_t(site_pointee(s))`; I did not audit that.

**3. should fix — the snapshot's own tests do not pass.** `scripts/run_tests.py` over the 38 added tests and 6 staging pins in the audit lane: 117 passed, 18 failed.
- `tests/memory/array_rows_param_wf.c:10` expects verified and gets `division-by-zero`. The lowering deliberately gives a row's element no cross-state tie (`src/vir/lower.cpp:6549`, `:28374`; listed in `il-analyst-state.md`). So its twin `tests/memory/negative/array_rows_param_wf_division.c` fails for that reason alone and pins nothing about ghosts per slot. Unchanged in the session worktree. Either the tie is built or the pair is rewritten in one state; my b01 `same_state` and b09–b12 are that form and behave correctly.
- `tests/memory/negative/array_reject_pointer_to_array_local.c:20`: expects `unsupported_type`, gets `unsupported_expression` (`src/backend/encode.cpp:18395`). The session worktree's encoder already prints `unsupported_type`.
- `tests/memory/negative/array_rows_forward_past.c:20`: a second `permission` row ("every cell of every row") is unlisted. Corrected in the session worktree.
- `tests/memory/negative/array_rows_reject_bare.c:26` and `array_rows_reject_forms.c:24`: unexpected front-end warnings. Both changed in the session worktree.
- Four staging pins fail in both modes: `array_param_reject_array_of_arrays.c`, `array_reject_matrix_forms.c`, `array_reject_struct_elem_array_member.c`, `struct_array_reject_members.c` (L41). These are the Flips A (E) rows, not yet applied; unchanged in the session worktree.

**4. should fix — rules built here with no C-level must-fail test** (invariant 2; the VIR self-test has cases for most). No added test expects `lifetime`, and only `matrix_row_pass.c` has a reads site.
- The scope exit when a callee keeps a cell, a row or a range of rows (l01–l06 fail `lifetime` or `permission` as they should).
- The pairing rows against a `reads` site (g04, g05, g08, g11) and from a forwarder (g13, g15, g17, g19, g22).
- The ghosts per slot (finding 3).
- A called declaration without a body that has a row parameter (the e_bodiless_called trio).
- `&m[2][0]` and the decay `m[2]` (a02, a13).

**5. note — the record amendments that are this part's rule text are not in the snapshot.** The snapshot's diff of `internal/decisions/0064-*.md` is empty; items 12 and 13 as amended exist only as uncommitted text in the session worktree. I audited against a copy taken at the start: `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/5906ab7b-15c3-4349-a714-1eb6ac7f87d6/scratchpad/E1/0064-session-copy.md` (sha256 c7a46583…2ab6). A commit of this tree alone would carry code without its record. Against that copy I found no place where code and paragraphs differ, other than findings 1 to 3.

**6. note — refusals of what is not yet lowered print check.cpp's backstop texts** (`unsupported_expression`), not an encoder diagnostic. Seen for a loop with a matrix or row parameter (`src/vir/check.cpp:3198`), global and `static` matrices, a structure with a matrix member (even when only its scalar member is touched: j07–j20), `v[i].a[j]` and depth 3. Expected mid-part; the final snapshot should not show them (edg-backend's own list).

**7. note — `m[1];` as a statement verifies in C and is rejected in C++** (d32). clang warns `-Wunused-value`. It has no effect.

**8. note — lint: the new two-binder row rule does not tie the receiver to a formal or to a `requires` partner.** A tagged bodiless method with an `ensures` permission row over its *result*, plus the length fact, draws no row objection:
```
// cerastes:trusted-contract a probe
method leak_rows(n: Int) returns (r: Ref)
  ensures forall k: Int :: { loc(block_of(r), k) } ((offset_of(r) <= k) && (k < (offset_of(r) + n))) ==> (len(member(loc(block_of(r), k), 0)) == 3)
  ensures forall k: Int, j: Int :: { loc(member(loc(block_of(r), k), 0), j) } (((offset_of(r) <= k) && (k < (offset_of(r) + n))) && ((0 <= j) && (j < 3))) ==> acc(loc(member(loc(block_of(r), k), 0), j).v_int)
  decreases _
```
The lint's only complaint is the missing map entries (M1). The encoder cannot emit it (a partnerless `ensures` range is rejected: f09). This is the trust level the one-binder rows have.

**9. note — message texts.** `uninit` on a matrix says "the array `m` of structures" (e_markers3). `&m[0][1] != 0` prints `of "?"` (d36). c15 names the second index first.

## The round's list, by item

- **Trap 1 (addresses).** Right in every probe. `&m[1][3]` is accepted; `&m[2][0]` and the decay `m[2]` fail on the first index; `&m[1][4]` is EDG's #175. Symbolic indexes fail on the right index (a08, a09, a14, a15). `i*3+j < 6` with `j < 6` fails the second bound (a10), so the row is never read flat. `int *p = m[0]; p[3]` and `p[-1]` are out-of-bounds; `*(&m[0][3])` is `permission`. `&m[0][3] == &m[1][0]` and `!=` are both `pointer-comparison` errors. The parameter forms behave the same (a16–a21). The first bound is strict wherever a second step follows.
- **Trap 2 (keys, ghosts).** `m[i][j] = m[i][j]++` and `m[1][2] = m[1][2]++` are `unsequenced_modification`. `m[i][0] = m[0][i]++`, `m[1][i] = m[1][2]++`, `m[1][2] = p[2]++` and every parameter form draw the path-precise row. Two reads in one state share a ghost only when both indexes match:
  ```c
  int f(int a[][3], int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[0][0] != 0 && 10 / a[0][1] < 100) CERASTES_ENSURES(r, cerastes_reads_range(a, n)) { (void)n; return 0; }  /* b09: division-by-zero */
  ```
  b10 (`a[1][0]`), b11 and b12 (`a[i][j]` against `a[j][i]`) fail the same way; the same-cell form verifies.
- **Row decay and counts.** A pointer kept past the block fails (c03, c04, c17, i17). `w(m[0], 4)` and `w(m[1], 4)` fail `permission` at the call ("needs to own `m[0][0..4)`"); a callee cannot reach the next row. With `n = 3` the other row keeps its values and the written cell is unknown (c10, c11, c13, c14). A scalar callee with a loop given a row behaves the same (k09–k12).
- **`Ptr(Array)` positions.** Rejected by the encoder: a local, a member, a result, both casts, `?:`, `==`, assignment, `*a`, `(*a)[j]`, `**a`, a bare read, `(void)a`, `if (a)`, the null guard, `a++`, `a + 1`, `&m[1]`, `&m`, `g(&a[1])`, `live(a)`, `owns(*a)`, a `pure` function's row parameter. Another row or cell type is the front end's #167 in both modes; C++ overloads resolve by row type (d20, d21). In check.cpp every node typed pointer-to-array must be in `array_addr_ok_`, and the insert sites I read are an `ElemAddr` base, a range atom's formal, and the whole argument with equal types.
- **Spellings and bounds.** For literal, outer-bounded, `(*a)[3]`, product, enumerator, `sizeof(int)`, macro, `row *a`, `row a[]`, `row a[4]`, a typedef of a typedef and `unsigned char` cells: index M−1 verifies and M fails, in both modes. A wrapped bound is a `conversion` error. Differing outer bounds are `array_parameter_mismatch`; differing inner bounds are #147 in C and two overloads in C++. The four `const` spellings, `volatile` and `[static]` are rejected; `int (*const a)[3]` is accepted. `restrict` follows item 19 as amended, including `restrict` on a prototype only (accepted, as the record says).
- **Declarations without a body.** Uncalled: verified with no VIR. Called with a contract: right (value, short count, unknown after `owns`). Called without one: `call_without_contract`. `const`, depth 4 and structure rows: rejected at the declaration.
- **Ranges over rows.** Fewer rows, a `reads_range` callee that writes, a contract read outside the range or the row (f03–f05), `old` (e_old_row and twins), partnerless or mismatched `ensures` counts (encoder), uninitialized cells at a call, count 0 and −1, partial ranges, two reads ranges over one matrix (f16, f17, f25), a reads callee that keeps (f26, f27): all right. The length fact is a `requires` line of the callee and an `assert` at every call and return; I found no path where it is assumed and not discharged, except a contract without a body (trusted).
- **Alias traps.** Every overlap is `permission` at the call and every disjoint control verifies (g01–g38, including reads sites, forwarders and a pointer matrix). **With the pairing row replaced by `assert true` in the kept Viper, Silicon's own precondition check still fails** in g01, g04, g06, g08, g09, g13 and g19. I checked the two-range slot row and the range-against-scalar-range row by hand; both are exact under `loc_inv` and `member_inv`.
  ```c
  void f1(int a[][3], int n, int *q) CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*q) && n > 0) CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns(*q) && a[0][0] == 1 && *q == 2) { (void)n; a[0][0] = 1; *q = 2; }
  int f(void) CERASTES_ENSURES(r, r == 3) { int m[2][3] = {{0, 0, 0}, {0, 0, 0}}; f1(m, 2, &m[1][2]); return m[0][0] + m[1][2]; }   /* g01: permission; with (m, 1, ...) verified (g03) */
  ```
- **Sequencing rows.** Right in 36 programs, both modes: overlaps are `unsequenced`, disjoint controls verify. `m[wr(m, 1)][1] = 4` verifies with the defined order (h35 `r == 4`; h36 `r == 7` fails). **With the row replaced by `assert true`, h05 and h10 verify**: nothing stands behind these rows, as the record says.
  ```c
  int wr(int a[][3], int n) CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0) CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1] == 7 && r == 0) { (void)n; a[0][1] = 7; return 0; }
  int wrow(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p[0] == 9 && r == 0) { (void)n; p[0] = 9; return 0; }
  int f(void) { int m[2][3] = {{0, 0, 0}, {0, 5, 0}}; return wr(m, 2) + wrow(m[1], 3); }   /* h05: unsequenced; wr(m, 1): verified (h06) */
  ```
- **Trusted methods.** One unit with 11 row types (i01) emits distinct names, among them `alloc_arr_row_int_3`, `_int_4`, `_long_3`, `_uchar_3`, `_bool_2`, `_ptr_int_3`, `_enum_1_E_3`, `_enum_1_E_13`, `_enum_2_E_3_1`, `_enum_2_E_3_3`. The name is one-to-one with (cell suffix, bound), and no scalar or structure suffix begins with `row_`. A false `check` after an allocation fails for int, bool, pointer, enum, long and unsigned char (i05, i20), so the contracts are not vacuous. The zero fill ensures only the two permissions it requires, the values and the flags. Every exit asserts and exhales exactly the allocation's two quantifiers and the liveness cell.
- **Structure values.** `value_cells`, `value_index_cells` and `copied_index_cells` match item 12 as amended (read, not run). I found no route by which a value of depth 2 or more is lowered: by-value parameter, result, literal, both copies, a call's member, an initializer, a bodiless declaration and `v[i] = v[j]` are all refused (j21–j40).
- **Gates.** `kOpenComputedAggregateTypes` is false; typedef'd or computed aggregate array types and the type operands of `sizeof`, `_Alignof` and `static_assert` are rejected by the encoder (j59–j65). `typeof(m[0])` (an array of scalars) verifies.
- **Not in this snapshot.** Loops (with a local matrix in any scope, a matrix declared after the loop, or a row parameter with or without atoms), global, `static` and member matrices, `v[i].a[j]` in each storage, depth 3 in each form, structure values of depth 2, and a matrix of structures in each storage and spelling are all refused. A matrix of pointers with address initializers is built and right (j53, i11, i12).
- **Lint.** Every mutated trusted method is refused (renamed, wrong length fact, wrong inner range, extra value fact, length fact in the zero fill, doubled clause, member 1, slot permissions, `requires 0 <= n`). A requires row without its length fact, an inner range of 4, a value fact and a literal first range in another method are refused. An amount `write / 2` or `amt_0 + amt_1` on a contract row is refused, so no rule of question 357's kind was loosened. The 140 lines of `tm1/lint-smoke-gone.txt` classify as 86 two-binder rows, 42 three-binder rows, 6 one-binder length facts with a count other than 1, and 6 headers of `alloc_arr_row_int_3` or `zero_arr_row_int_3`.

## Reproduced and not reproduced

**Reproduced:**
- The self-test in the audit lane: 2884 lowering cases, 485 rejection cases, 0 problems.
- Every outcome above, in both modes.
- The mutations of pairing and sequencing rows.
- The lint experiments, and the classification of the 140 lines.
- The emitted `alloc_arr_row_int_3` and row-parameter contract text against il-analyst report 1.
- The frozen base's rejection of the one-dimensional return forms.

**Not reproduced:**
- `vprdiff` neutrality (7104 identical) and `rejections.py`.
- `test_lint_viper.py` (1192 tests).
- The lint before and after over `tests/viper-smoke` (classified, not rerun).
- The il-analyst's own mutation checks.
- The test-mutator's native compiles.
- Any timing claim.
- No probe compares with the base other than r1–r4.

## Probes

- **Local directory (outside the repository):** `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/5906ab7b-15c3-4349-a714-1eb6ac7f87d6/scratchpad/E1/`. It holds `p/` (the probe sources), `run.sh`, `sum.sh`, `OUTCOMES.txt` (one line per run), the raw `out-*.txt`, the five diffs, `notes.txt` and the record copy.
- **In the audit lane:** `build/audit-E1/` (sources, `.vpr`, `.map`, `.out`, the `*_mut.vpr` mutants, `lint/`, `lintall.out`, `vir/`, `tests.out`).
- **Count.** `OUTCOMES.txt` has 958 runs and 16 more came later; no timeout. About 70 of them are not checks, because the probe failed for a reason of its own:
  - first versions with `(void)a` on a row parameter: f16, f17, f19, f20, f24, f25, g05, g11, g22, g23, j79, j80;
  - a wrong `cerastes_forall` call: j75–j77, j81–j84, in two rounds;
  - the first k batch (misplaced loop annotations), k07 (undeclared `i`) and k08;
  - d29, which fails only on my own arithmetic for `h` (the sizes sum to 48); I did not read its raw output, so I cite nothing from it.
- **Misnamed probes.** i07_partial_fill_wrong and g27_callee_alias_claim_wrong verify, and that is the right outcome for their texts.
- **Things I wrote.** In the audit lane, `run_tests.py`'s usual output under `build/` and everything in `build/audit-E1/`. In lane work's container, four files in `/tmp/audit-E1-base/` for single-file runs of the frozen binaries. Nothing in any repository checkout.

## What I read

**In full:**
- The encoder's diff (`src/backend/encode.cpp`, all 2900 diff lines).
- The lowering's and checker's diff (`src/vir/check.cpp`, `lower.cpp`, `vir.cpp`, `vir.h`), with these around them in the source: `leaf_ranges_disjoint`, `elem_addr`'s head and tail, `elem_slot`, `member_ref`, `in_range`, `flat_elem_base`, `cell_suffix`, `struct_suffix`, check.cpp's `ElemAddr` case and its `array_addr_ok_` sites.
- The lint's diff.
- The briefing; plan sections 1, 6, 7.
- Record 0064's terms and items 1–14 with the amended paragraphs.
- edg-backend reports 2–6 and its state file; il-analyst report 1 and its state file; test-mutator reports 1–3.

**Judged by probes only, or not read:**
- `src/viper/selftest_cases37.inc`: names by prefix only (34 matrix, 29 rej, 9 rowpair, 8 rowparam, 16 rowrange, 4 rowseq).
- `scripts/test_lint_viper.py`'s diff and the fixtures.
- The unchanged bodies of `call_atoms`, `atom_returns`, `range_atom_value`, `contract_read` and `wf_method` beyond their diff hunks.
- The gated draft paths of the encoder (global initial values, value trees, deep initializers, whole copies): read but not exercised past check.cpp's refusal.
- Record 0064 items 15–19, with item 17; records 0063 and 0060.
- The il-inventory chapter on S48; handoff section 3.
- The earlier audit reports.
- `test-mutator-state.md` and edg-backend report 7.
- The new tests' texts beyond the eight I quote or ran by hand.