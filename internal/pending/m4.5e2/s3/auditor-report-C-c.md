# Audit round C-c, snapshot refs/tmp/e2-j42 (7a9702eb), the joined tree of Part C

**Result: no wrong program that the record accepts verified, but the snapshot should not be committed as it stands.** One accepted form ends in exit 3 where the base rejected it cleanly (blocking). A constant negative offset is still accepted in three spellings, and the function then verifies vacuously. The staged tests are not green in the real harness, although report 14 calls 210 of 212 runs MATCH.

Everything ran in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local`; all probe files are under its `build/audit-C-c/` (called `A/` below; `A/ledger.txt` maps findings to files, `A/results.txt` has one line per run, 528 runs). Nothing was edited, committed, rebuilt or checked out. `git status --short` is empty in the lane, the audit worktree and the main checkout; `ps` shows no process of mine.

## 0. First: what verifies and should not

**V1. Should-fix: a constant negative offset of an atom is accepted in spellings `eval_const` cannot evaluate, and the function verifies whatever its body does.** The record (item 8, "As built") says a constant negative offset is refused in two places. Each function below verified with `CERASTES_CHECK(0 == 1)` in its body (line 14 of each file; table `A/e/table.txt`):

```c
int f(int *p, int n, int k) CERASTES_REQUIRES(cerastes_owns_range(p + (-1 >> 1), n) && 1 <= n && n <= 3 && 0 <= k && k <= 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p + (-1 >> 1), n)) { (void)p; (void)n; (void)k; CERASTES_CHECK(0 == 1); return 0; }
```

| Spelling | Modes that verify | File |
|---|---|---|
| `p + (-1 >> 1)`, `owns(p[-1 >> 1])` | c23, c++20 | `A/e/e_r05.c`, `e_e01.c` |
| `p + (-(1 << 3))`, `p + (0 - (1 << 3))` | c23, c++20 | `e_r35.c`, `e_r36.c` |
| `p + ((__int128)0 - 1)` | c23, c++20 | `e_r21.c` |
| `p + (QM + 0)`, `p + (0 - QP)`, `owns(p[QM + 0])` (`enum E { QM = -1, QP = 1 }`) | c++20 only | `e_r17.c`, `e_r19.c`, `e_e05.c` |

- **Cause:** `eval_const` (check.cpp:61) answers "unknown" for a shift, for a C++ enumerator (`fits` is false for an enumeration type) and for a 128-bit operand, so check.cpp:2087 lets the atom through; the encoder's `front_end_integer_value` sees no value for an unfolded operator.
- **Severity:** the same hazard C-b's W1 had. I ran a caller for each class (`A/v/v1_shift.c`, `v2_shl.c`, `v3_enum.cpp`, `v4_int128.c`, `v5_enum2.cpp`): a caller over a local array and a caller over a parameter both fail `permission` at the call. No caller verified.
- **Refused as it should be (34 spellings, both modes):** `0 - 1`, `1 ? -1 : 0`, `~0`, `3 / -1`, `-5 % 3`, `!0 - 2`, `true - 2`, `(int)sizeof(int) - 8`, `-(2 - 1)`, `INT_MIN`, `cm + 0`, `(long)(0 - 1)`, `-1 & -1`, and the rest of `A/e/table.txt`.
- **Reported by another row, not silent:** `0u - 1`, `sizeof(int) - 8`, `2147483647 + 1` (`overflow`), `(unsigned char)(0 - 1)` (`conversion`), `-1 << 0` (`shift`).
- **Fix that fails closed:** refuse an offset built only of constants that `eval_const` calls unknown. Otherwise the record's sentence needs the limit.

No other probe verified against its expectation.

## 1. Findings

### X1. Blocking: exit 3 on a `pure` application at an offset whose callee has a quantified clause with a read the bound variable does not index

This is a regression: the main checkout's binary (built 2026-12-03 09:11, before session 3) rejects each program with exit 2; the joined tree gives exit 3.

```c
// common header of A/b/b5a.c, b5b.c, b5d.c
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
// b5a.c (contract): exit 3, four internal errors
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(ge_first, p, n) && minfirst(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
// b5b.c (check): exit 3
int f(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(minfirst(a + 1, 3) == 1); return a[0]; }
// b5d.c (loop invariant): exit 3
int f(void) { int a[4] = {9, 1, 2, 3}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && minfirst(a + 1, 3) == 1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
```
- **Messages:** "a read the bound variable does not index, under a quantifier whose pointer argument is at an offset, reached lowering (record 0065 item 10)" (b5a, b5d); "a read the bound variable does not index in a quantifier of a `check` reached lowering" (b5b). b5a adds three more internal errors.
- **Cause:** `forall_shape` refuses this read at a written quantifier (check.cpp:2955 to 2960). `apply()` (check.cpp:6372 to 6427) has no such rule for a callee's quantified clause, and `apply_site_forall` (lower.cpp:29692) hands the offset argument to `forall_expr`, whose backstop is `fq_resolve` (lower.cpp:11825).
- **Both modes.** Outputs of main's binary are in `A/base-out/`.
- **Controls:** the same in a contract with a bare argument verifies (`A/b/b5e.c`). The callee's clause using its pointers as values works at an offset: `A/b/b5f.c` verifies `pf(p + 1, p + 1, n - 1)` and fails `pf(p + 1, p, n - 1)` at L6.

### T1. Should-fix, test infrastructure: the staged tests are not green in `run_tests.py`

I ran all 108 staged files (212 runs, `A/st-src/`, `A/st-out/`). By category and line as a multiset, 208 runs match (`A/stcmp.py`). But:

- **Fifteen files (19 runs) print warning #550-D with no `frontend-warning` row.** `run_tests.py` treats that as a failure (parse_verify_output, lines 1840 to 1848: "tests are warning-free"). I ran that function on a separate-stream run of `ptr_spec_check_add.c` in c++20: one problem, "a front-end diagnostic in a run that reached Silicon … warning #550-D: variable "k" was set but never used".
  - Positives: `ptr_spec_check_add.c`, `ptr_spec_check_base_offsets.c`, `ptr_spec_diff_operations.c`, `ptr_spec_global_const_offset.c`, `ptr_spec_order_do_once.c`, `ptr_spec_static_neighbours.c` (c++20 each).
  - Negatives: `ptr_spec_check_add_wrong.c`, `ptr_spec_diff_operations_wrong.c`, `ptr_spec_order_members_wrong.c`, `ptr_spec_reject_diff_operands.c`, `ptr_spec_static_neighbours_wrong.c` (c++20); `ptr_spec_order_do_once_wrong.c`, `ptr_spec_reject_static_pairs.c`, `ptr_spec_static_neighbours_vars_wrong.c` (both modes).
  - Doc example: `pointer_order_statement_error.c` (both modes).
- **`negative/ptr_spec_offset_struct_range_short_wrong.c` prints two `permission` errors at L33 and two at L42 against one row each.** `run_tests.compare_errors`, run on the saved output, gives two problems ("unexpected error: permission @ L33", "@ L42"). The session's sixth probe holds the same four errors and is listed MATCH.
- **Why report 14 says MATCH:** `build/m4.5e2/edg/cmp50.py` compares sets (`eset==gset`) and never reads warnings.
- The pin copy `pins/range_struct_reject_later.c` still holds the rows Flips C removes (L26, L33, L45), as report 14 says.

### T2. Should-fix: rules of item 10 whose only twins are self-test cases

Found by grep over the 98 staged files and 6 doc examples; I did not read every file. No C-level test for:
- a quantifier at an offset, or a reading application at an offset, in a loop invariant (only the non-reading `pick(a + 1, 0)` appears there);
- the argument's own bound row at a quantifier or an application (`out-of-bounds` at `a + 5`);
- the framing of a quantifier or an application at an offset (no `permission` row in any forall or apply test);
- the flag row (`uninitialized`) at an offset;
- a quantifier at an offset in an `ensures`;
- a `pure` callee with a quantified clause applied at an offset;
- `c + p` (by instruction, question 539).

My probes for each: `A/a/a6_check_pos.c`, `a7_wf.c`, `a9_*.c`, `A/b/b1` to `b4`, `b3s_*.c`, `b6*.c`.

### Notes

- **N1. Older exit 3, not this session's:** the callee above in a `check` with a bare argument (`A/b/b5c.c`, `minfirst(a, 3)`) exits 3 on main's binary too. For M4.8's list.
- **N2. Timeout, older:** a loop invariant with two `pure` applications over one local array does not finish in the driver's 300 s (`A/b/b3s_n_ok.c`, `b3s_n_w0_ok.c`, both modes). The zero-offset control `A/b/b3z_n_ok.c` times out too, on this tree and on main's binary. One application alone takes 10 s (`b3o_n_ok1.c`, `b3o_n_ok2.c`). `cmp.py` labels these runs EXIT3; they are timeouts.
- **N3. Question 539:** `1 + p` gives byte-identical Viper to `p + 1` in both modes, in a contract and a check, for a quantifier and an application (`A/q/q539_cp.c` against `q539_pc.c`). Only message spellings differ (`1 + a`, `(1 + a)[0..3)`). Every wrong twin fails alike. The encoder builds one node for both (`offset_argument_form`, encode.cpp:15740). Accepting it cannot be wrong; it is only inconsistent with question 508.
- **N4. Where a refusal points:** a read the bound variable does not index, or a pointer argument used as a value, under an offset argument is reported at the `pure` function's line, not at the quantifier (`A/d/d_q10.c` to `d_q12.c`, `d_i04.c`). In a `check` it is at the site (`d_k06.c`).
- **N5. "Not a constant" wording** also answers `p + true`, `p + +1`, `p + -(-1)` and `p + (2 - 1)`.
- **N6.** `pick(p - 1, 0)` and `pick(p + -1, 0)` are refused although the callee reads nothing; `pick(p + k, 0)` verifies. Fail closed.
- **N7.** In C++20 a non-`static` global has no known initial value in `main` (`A/c/c1_00b_ok.c` L17 on the bare `h`). Unrelated to offsets.

## 2. Verdict per item

**A. Item 10**

1. **The tie: holds.** Every wrong caller fails `precondition` and every right one verifies, both modes.
   - `A/a/a1_tie.c`: `(p, p + 1)`, `(p + 1, p)`, `(p + 1, p + 2)`, `(p + 2, p)`, equal offsets `(p + 1, &p[1])` under `<`, three arguments `(p, p + 1, &p[2])` and `(p + 2, p, p + 1)`; 15 wrong callers.
   - `A/a/a2_tie_callee.c`: what a body may conclude; 7 false checks fail.
   - `A/a/a3_tie_index.c`: `a[i + 1]` and `a[i - 1]` inside f with an argument offset.
   - `A/a/a4_tie_frame.c`: a held range at an offset; `A/a/a5_tie_alias.c`: two roots with `q == p + 1`, with and without argument offsets.
   - Check position: `A/a/a6_check_pos.c` (`t_*`); global arrays: `A/c/c1_08`, `c1_09`.
   - Read: `fq_ival`, `fq_slot_from`, the antecedent at lower.cpp:12036 to 12041. Every reader of a class's constant goes through those two functions (grep of `.c`, `.ac`, `fq_slot`).
   - **Are C4-T0 and C4-T1's cases the spike's false claim?** Yes: both use a strict relation and a false `ensures`, as `tests/viper-smoke/memory/s52_e_two_classes_post_wrong_fail.vpr` does. The reflexive caller side, where a dropped tie makes a wrong call pass, is pinned only at C level (`ptr_spec_forall_two_args_caller_wrong.c`).
   - One of my own lines fails for incompleteness: `a3` L30 cannot derive `n == 1` from an unsatisfiable quantifier.
2. **Index and framing: holds.**
   - `a4`: reads below and past a held range draw `permission` in f__wf.
   - `a6`: values, flag row, bound row (`a + 5`, `a + 4` with count 1), permission rows, null.
   - `a7`: f__wf ties. The overflow row of `p[0] + 1` beside `forall(lt100, p + 1, n - 1)` fails; `p[1] + 1` passes. A written element under an `owns_range` loses the fact. The split-holder claim (`reads_range(p, 1)`, `owns_range(q, n)`, `q == p + 1`, body writes `q[0]`) fails its postcondition.
   - `a8`, `b6a` to `b6c`: callers with a derived base, `i++`, recursion, a second pointer.
   - `a9_*` (16 files): a quantifier at an offset in a loop invariant.
3. **The `pure` application: holds, except X1.**
   - `A/b/b1_apply_contract.c`: value, frame one past at each end, cell atom, callers. `b2_apply_check.c`: named array and parameter, flags, bound. `b3s_*`: invariants. `b4_apply_quant.c`: `apply_site_forall` in three positions.
   - **"Needed no change", checked on emitted text:** in `A/vpr/b1_apply_contract.c.c23.vpr`, `f_f_past__10__wf`, the frame row is `block_of(loc(block_of(p), offset_of(p) + 1)) == block_of(p) && offset_of(p) <= offset_of(loc(…)) && offset_of(loc(…)) + n <= offset_of(p) + n`, and it is the row that fails (L13).
   - **The null of `p`:** in a contract it is the argument's own row in f__wf (`p_p__0 != null`, first row of that method; `h_null` reports `null-dereference`). In a check: "adds to `p`, which may be null" (`b2` L31, `a6` L35). In this tree `apply_check`'s null row is over the root, not trivially true.
4. **Question 510: holds.** `A/c/c1_*` (19 files): checks and invariants over a `static` global and a `static` local; wrong twins fail. The C++20 evidence for the twins over `h` and `s2` is the `_st` reruns with `static` (`A/c/*_st.c`). In a contract all six forms are refused (`A/c/c2_q510_contract.c`).
5. **Still refused: holds.** `A/d/table.txt`, 92 files, 184 runs: every R-marked form is rejected in both modes, no exit 3.
   - Covered: `p - c`, a variable offset, negative constants, unfolded constant operators, `&x`, a conditional or a dereference below the top node, nested `(p + 1) + 1`, an address-taken pointer, a structure pointer under a binder, a `pure` function's own requires, ensures and body, a read the bound variable does not index, the pointer as a value, 17 digits.
   - C++'s `&*(p + 1)` is refused; C23 accepts it.
   - Accepted as constants: `1u`, `1L`, `(int)1`, `'a'`, `sizeof(int)`, 16 digits (the last three fail their bound row). `p + QP` verifies in C and is refused in C++.

**B. Round C-b's fixes**

- **F1: holds.** Each row is `live_cell(site_root(o, true, …))` against the block's liveness cell and reads nothing else of `o` (lower.cpp:9319, 20292, 20456); `site_root` returns the parameter's place and adds no offset. The four block staged tests match.
- **Five guards spot-checked, all hold:** `block_ptr` (every caller loops over block sites); `cov_of` (every call under `is_output`); lower.cpp:18950 (after `site_takes_cell`); 21090 (`site_has_arrays`); 12622 and 12640 (range sites left above).
- **W1: closed for C-b's probes; V1 is the residue.**
  - `eval_const`: an overflowing expression, a division by zero, an enumeration constant and a 128-bit value are "unknown". A `bool` is a value never below zero, and `true - 2` folds to -1.
  - An unknown offset that is always negative does no more than make the `requires` unsatisfiable: an offset atom always sits in a `requires`, because a partnerless `ensures` range is refused.
  - The unrecorded choice (`(unsigned)-1` refused) is pinned by the staged unsigned test, which matches.
- **F4: holds in both orders** (`A/s/s2_07.cpp`, `s2_08.cpp`; the staged respelled test matches). It is the encoder's alone: `atom_partners` has no element status. Harmless.
- **F2: holds.** The five cases are C-b's programs (read in `selftest_cases43.inc`), and each log under `build/e2s16-mut/` says "expected errors, but the program verified". Read, not rerun.
- **F3: holds, ran.** With the variable set the summary ends "this run is NOT a pass" and the exit status is 1 (`A/selftest-skip.log`).
- **Messages: hold.** `A/m/m1_uninit.c`: `a[1..4)`, `(a + 1)[1..4)`, `a[i + 1..i + 1 + 2)`, `a[1]`, `(a + 1)[j]`, `*(a + 1)`, `a[1 + 2 - 1]`, `s.v[1]`. An unspelled argument (`a + i++`, `c ? a : b`) keeps the callee's spelling. With `2 * k` and `k := i + 1` no substitution is made (`A/m/m2_subst.c`). No wrong element is spelled.

**C. What C-b did not read**

- **Read, nothing found:** `make_range_atom`, `offset_base_form`, `element_atom`, `spec_range_atom`, the pair test (encode.cpp:17108 to 17165), the `owning` merge (6895 to 7000: a merge only at a zero offset, anything else refused), `range_sites`, `range_atom_operands`, the partner rule (check.cpp:1920; vir.cpp:2150 to 2181), `pure_contract_rules`, `cell_outside`, `atoms_disjoint`, `place_disjoint`, and the sequencing atom's construction in `call` (lower.cpp:16470 to 16590).
- **`atoms_disjoint`'s mixed branch ignores the plain side's offset.** By reading that is equivalent: a non-empty plain range that meets a leaf lies in one member block with its base.
- **Trap 3:** the two "two homes" literals are encode.cpp:14960 and 14975. They keep refusing the M8 bases (`A/s/s2_06.cpp`; `d_s01` to `d_s03`).
- **C++ spellings: hold.** `A/s/s1_cpp.cpp`: positives verify, 7 wrong twins fail. `A/s/s2_00` to `s2_14`: refused at their line. `cerastes::forall` with a lambda is rejected as before.
- **Text mutants** (c23, pinned Silicon run directly, `A/mut/*.vpr` with `.sil.txt`):

| Row | What I ran | Result |
|---|---|---|
| X3a | caller state built in the Viper (the cell held at 9/20 of the liveness amount, so each amount fits and the sum does not); unmutated, then the sum term without the offset | unmutated: one error, the cell's sum row; mutated: "The precondition of method f_hc__1 might not hold" |
| X3b-2 | the same on `e2c3b5_x3b_cell_inside_ok` | the same; precondition of `f_kx__0` |
| X3b-1 | the same on `e2c3b5_x3b_range_inside_ok` | as specified, the other range's own sum row still fails; with both directions neutralised: precondition of `f_kr__0` |
| M4 | wrong return program `A/x/w_ret.c`; the shape row without the offset; every return row deleted | the permission row still reports; with no rows: "Postcondition of f_f__0 might not hold" |
| G2b | not mutated on its own case | the same postcondition backstop |
| L-in-range | not mutated on its own case; wrong loop `A/x/w_loop.c`, every back-edge row deleted | "Loop invariant … might not be preserved" |

  None verified. For a partnered atom M4's row follows from the `requires`, so it cannot fail alone.

**D. The encoder's final form: holds as far as read.**
- I read all 25 `kPointerArithmeticAnnotations` sites. Each closed arm is either the older text of a refusal the open arm still makes, or a blanket refusal replaced by a build path with its own tests (`pointer_arithmetic_position`, `annotation_position_refusal`, `offset_base_form`, the element atom, `old(*(p + i))`, `*(p + i)`, `argument_form_node`, `forall_base_ok`, `forall_site`, the application's argument, `&p[e]` in a contract).
- I found no form whose only stop was a dead arm. This rests on reading and on the probes above, not on a proof.
- The `kOffsetAtomsLowered` constant and the final refusal are gone; the three re-pointed texts read true.
- The old ordering text (encode.cpp:13395) was not reached by five probes (`A/o/o1.c` to `o5.c`).

**E. The join's evidence: holds, reproduced** (`A/repro.done`).
- Self-test: "4080 lowering cases written, 698 rejection cases checked, 0 problems"; the base's 7,476 files byte-identical; 684 new.
- Regeneration: 7,832 written; `vprdiff`: 7,832 identical, 0 differences.
- Rejection corpus: 2,758 runs, 4,215 lines, identical to `e2s3-e56/rej.txt`. The 22 differing runs are the 11 files report 14 lists, each named by Flips C or question 501; none other.
- I read the ten lifted programs: all correct. A copy of each with `CERASTES_CHECK(0 == 1)` in its body fails in both modes (`A/vac/`), so none verifies vacuously.

**F. The staged tests:** T1 and T2.

**G. Messages and old programs: holds.** Item 10's texts name the C construct (list in `A/d/`; notes N4, N5). No existing program's Viper changes (the regeneration and the self-test comparison above).

**The four closing questions**
- Wrong program that verifies: none beyond V1's vacuous functions.
- Exit 3: X1 (new), N1 (older), N2 (timeouts).
- Rejected form accepted: V1.
- `internal` row a wrong program can reach: none seen (`grep 'error: internal'` over `A/out/` and `A/st-out/` finds only X1's files).
- The three diffs add no `inhale`, `assume` or axiom; the kept Viper holds none.

## 3. Not read, not run

- **Not run:** `check.sh`, `run_tests.py` as a whole (two of its functions were called on saved outputs), the lint, any mutant build, any text mutant of the tie, `*a` under an application (X1's `a[0]` only).
- **Text mutants:** c23 only; X3a and X3b on a permission state built in the Viper, not on a C program; G2b and L-in-range not on their own cases.
- **Not read:** the rest of `call` and `ret`; the bodies of the new self-test cases (five case comments read); a wrong-reason review of the 70 staged negatives (only what T1 and T2 show); record 0065 from item 12 on; lint-owner reports.
- **Not determined:** when check.cpp:2074 (a `bool` offset type refused) can fire, since `owns_range(p + b, n)` with a `bool` parameter verifies (`A/s/s2_15.cpp`).

## 4. Lane state and deviations

- `A/` holds 472 MB. `A/vir` (90 MB), `A/vir-skip` (90 MB) and `A/regen` (264 MB) are reproducible and can be deleted.
- I ran the main checkout's binary (`/home/mborland/Documents/cerastes/cerastes/build/cerastes`) on six probe files to date X1, N1 and N2; outputs went to `A/base-out/`.
- I stopped my own C++ run of `b3_apply_inv.c` (rc=143); the c23 run had hit the 300 s limit.
- The question 539 comparison wrote four small files to the session scratchpad under `/tmp`; they are removed.
- My runner merges stdout and stderr; T1's warning check used one separate-stream run.
- Longest runs: 300 s (N2), 152 s (`c1_13_w.c`, a correct `invariant-preserved`); everything else under 60 s.
