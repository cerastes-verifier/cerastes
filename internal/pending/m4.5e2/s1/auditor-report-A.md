# Audit round A: M4.5e2 Part A, snapshot refs/tmp/e2-a01 (5c93cc21)

**Result:** nothing blocks. No wrong program verified in about 480 `cerastes verify` runs of my probes or in 369 harness runs over 141 pin files. I found no new `inhale` or `assume`, no trusted text and no axiom. There are four should-fix findings and five notes.

## How I worked
- **Read:** the diff `b1344a78..5c93cc21` of `src/` (`encode.cpp`, `lower.cpp`, `check.cpp`, `vir.cpp`, `vir.h`); plan §5.1, §8 (Part A) and §11 (Flips); record 0065 items 1 to 12 and 26; record 0028 items 2 and 3; record 0059 items 4, 9 and 10; and the reports il-analyst-2-2, edg-backend-3, -4 and -6, and lint-owner-2.
- **Ran:** everything in lane `audit` (4 jobs, one command at a time). Probe sources were under `build/audit-A/` (`b2` to `b7` subdirectories), outputs under `build/audit-A/out/`, and the harness log in `build/audit-A/pins-run.log`.
  - **The lane `~/cerastes-e1e2/audit` was removed at about 19:25 UTC while I worked.** At 19:28 the box lists only `base il lint`. Every probe output and log there is gone.
  - Local copies of every probe source are in the scratchpad directories `audit-A` to `audit-A7`. The collected outcomes are in `res1.txt`, `res2.txt`, `summary.txt` and `joined.txt`.
  - Earlier, at about 19:00 UTC, `mkdir` in `/work/cerastes` failed once with "Disk quota exceeded" and worked a minute later.

## Findings
1. **Should fix: a call's permission message spells a C expression that means something else** (invariant 7).
   - Where: `src/vir/lower.cpp:9935`, `"*" + txt`, where `txt` is the argument's spelling without parentheses.
   - `set(p + 2)` gives "calls `set`, which needs to own `*p + 2`, without owning it". In C that reads as `(*p) + 2`. Probes: `l_call_onepast_bad.c` L12, `t2_struct_call_bad.c` (`*p + 3`).
   - The subscript twin `set(&p[2])` gives `p[2]` (`x_call_text_sub.c`).
   - Fix: `"*" + postfix_operand_text(txt)`, or spell the place as `p[2]` or `*(p + 2)`.
2. **Should fix (lint): the lint refuses the Viper of a structure copy from a `Sub` element when the structure has an array member.**
   - Program: `struct Q { int a[2]; int k; }; struct Q *p = v + 1; struct Q t = *(p - 1);`.
   - Verification is right: `t_arrmember_copy_sub_ok.c` verifies and its wrong twin `_bad` fails.
   - Both are refused by `lint_viper.py` at `.vpr` line 154: "`forall` outside the shapes of decision 0059 … `t__8` bound to `loc(member(t__9,0), 0)`". The cause is line 148, `t__9 := loc(block_of(v_p__1), offset_of(v_p__1) - 1)`, which the lint's canonical chain does not take.
   - The subscript twin `p[-1]` (`offset_of(v_p) + v_copy_index`, `c3_copy_subscript_neg.c`) and the `Add` twin `*(p + 1)` (`c3_copy_add.c`) lint clean.
   - It fails closed: a test of this shape would fail `check.sh`. It contradicts lint-owner-2's "the current lint already passes every row … on real text"; their 13 fixtures do not have this shape.
   - Lint scope over my probes: 313 kept `.vpr` files, and only these 4 are refused.
3. **Should fix (inherited, older than Part A): a wrong program reaches an `internal` row.**
   - `int *f(struct P *p)` with `owns_range(p, 3)` doing `return &(p + 3)->x;` prints the correct user error (`out-of-bounds: forms `p + 3`, whose index may be outside the object `p` points into`, `.vpr` 69 to 71: null, lifetime, bound). It also prints "internal check: the pointer a function returns is well-formed (cerastes bug …)" (`.vpr` 84), so the run exits 3.
   - Cause: nothing gives the member block's length at slot `off + 3`.
   - The subscript twin `return &p[3].x;` (`t2_addr_member_past_sub.c`) does the same, so this predates Part A. It fails closed.
   - Fix: make the result's `WF` row survive a failed bound row, or report the bound row only. This belongs with M4.8's internal errors.
4. **Should fix: Part A's last two fixes have no C-level must-fail pin in e2-a01.**
   - The struct-copy `stable()` form fix and the sequencing over a `Sub` element are pinned only by VIR self-test cases (`e2a_a3_seq_sub_same_element_fail`).
   - The session worktree's later `ptr_arith_deref_add_one_past.c` adds an `unsequenced` row at L21 for the second.
   - Candidate pins from my probes: `t_copy_sub_ok.c`/`_bad.c`, `t_copy_sub_param_ok.c`/`_bad.c`, `t_store_sub_ok.c`/`_bad.c`, `q_seq_sub_local_bad.c`/`_ok.c`, `q_seq_member_sub_direct_bad.c`, `q_seq_row_sub_bad.c`.
   - Also before Commit 2: the harness reports invariant-2 errors on `ptr_arith_call_interior.c` and `ptr_arith_operand_types.c` (a positive test without an `error` twin).
5. **Note: the evidence about folded forms.** edg-backend-3 row 4 and report 4 say `return ga + 2;` is a folded `ck_address` constant and stays refused under `const_depth == 0`. I could not reproduce that.
   - The IL of `return ga + 2;` is a plain `eok_padd` (`cerastes-fe.sh --c23 --il_display`, `operation.kind: eok_padd`, seq 177).
   - e2-a01 accepts it in both modes with item 2's bound row (`f_gaddr.c`).
   - `return ga + 5;` gets `out-of-bounds` (`g_ret_past.c`); `*(ga + 4)` gets `out-of-bounds` (`g_deref_past.c`); C++'s `return &g + 2;` gets `out-of-bounds` (`g_scalar_addr.cpp`).
   - Only `int *q = ga + 2;`, `set(ga + 2)` and `int *e = gm[1] + 3;` are folded; they keep the "folded to a constant" refusal (`g_local_init.c`, `g_call_arg.c`, `rg_global_matrix_ok.c`).
   - The accepted forms are what item 2 / question 474 intend, and none verifies wrongly. `global_address_arith_cpp.cpp` still passes as rejected (its Flips A row is not lifted here).
6. **Note: the gate table in edg-backend-4 is out of date.**
   - It says the encoder's flag or predicate is the only stop in annotations once A2/A3 land. In e2-a01 `check.cpp` also refuses every form outside Body, LoopCond and Assert:
     - `pointer_arithmetic_position(ctx)` at `check.cpp:5654`;
     - used in the ElemAddr case at 4711, PtrDiff at 4690 and orderings at 5781.
   - Every one of my annotation probes stopped at the encoder's refusal. My evidence that `check.cpp` refuses too is the 627 self-test rejection cases (0 problems, reproduced) plus reading.
   - The lowering backstops are reading only: `lower.cpp` 6893, 14044, 13799, 14270.
7. **Note: texts.**
   - `(&x) + 2` is shown for `&x + 2` (`s2_xaddr_scalar_bad.c`).
   - An `==` message shows the decayed `b` as `&b[0]` (`e_eq_onepast_other.c`); the `==` path is untouched, so this is probably older.
   - EDG's warning #170-D "pointer points outside of underlying object" fires on `a + 4 - 2` (`s1_compose_bad.c`). It is not a cerastes rule (record 0059 item 4 turned #175, not #170, into an error), so pins with such a form need a `frontend-warning` row or a decision.
8. **Note: the pins as shipped in e2-a01, for the test-mutator.** No failure is a wrong program verifying.
   - Flips A pins: `array_reject_pointer_arith` and `reject_struct_member_arith` (now `pointer-comparison` at L16), and `global_array_reject_expressions` L37.
   - Part B's `ptr_step_*`, with the gate closed.
   - Part A pins written ahead:
     - extra rows: `ptr_arith_add_null` (lifetime L10), `ptr_arith_deref_add_one_past` and `ptr_arith_struct_elem_past_end` (permission, record 0059 item 4's double row), `ptr_arith_diff_two_objects` (overflow L20);
     - `ptr_arith_add_param` and `_param_past`: `*(m + i)` rejected, and C++ `&*(p + i)`;
     - `ptr_arith_global_past_eq_other.cpp`: folded;
     - `ptr_arith_reject_shapes`: `spec_call_in_code` at L90;
     - `ptr_arith_reject_pointee` and `_int_minus_ptr.c`: header;
     - `ptr_arith_diff` in c23: C folds the local difference;
     - `ptr_arith_add_array`: overflow at L64.
   - `(void *)p < (void *)&p[1]` is refused at the cast's type (`unsupported_type`), not by the pointee test (`p_void_order.c`). The session worktree's corrected `ptr_arith_reject_pointee.c` L21 expects `unsupported_expression`.
9. **Note: dangling returns.** `return e - 1;` with `int *e = a + 3` over a local array verifies (`l_ret_local_bad.c`, no contract). By design `returned_local_address` does not look through a pointer variable (item 2, trap 7). Not run: a caller twin that dereferences the result, and the twin `int *q = &a[1]; return q;`; the lane was gone (files `d_ret_dangling_*.c` in `audit-A7`).

Two exit-3 cases kept apart:
- `return &(p + 3)->x;` is finding 3: a wrong program, older than Part A.
- `return p + 3;` from a `struct Q *` function whose structure has an array member (`t2_q343_arrmember_ret.c`) is a correct program at exit 3. That is question 343's listed limit until Part X.

## Round A, item by item
- **Rows against record 0028 items 2 and 3: holds.**
  - `p - q`: `p_const_mixed_diff.c++20.vpr` 58 to 62 shows lifetime of `p`, lifetime of `q`, one object (`p != null && q != null && block_of(p) == block_of(q)`), the `long` overflow row, then the value `offset_of(p) - offset_of(q)`.
  - Ordering: `c_order_bool.c++20.vpr` 62 to 65 shows lifetime, lifetime, one object, then `offset_of(p) < offset_of(q)`.
  - `p + 1`: lines 58 to 61 of the same file show the lifetime row of `p`, the bound `!((off+1 < 0) || (len < off+1))`, and the value `loc(block_of(p), offset_of(p) + 1)`.
  - A pointer base draws null, then lifetime, then the bound (`t_addr_member_past_bad.c23.vpr` 69 to 71).
  - Deviation: C++'s `null + 0` and `null - null` are reported (`c_null_add.cpp`, `c_null_diff.cpp`). That is stricter than 0028 and is question 468's listed limit.
- **The `Sub` offset is an exact subtraction for unsigned and negative operands: holds.**
  - `s1_sub_unsigned_ok`/`_bad`, `s1_sub_neg_ok`/`_bad`, `s1_add_char_ok`/`_bad`.
  - `p - 4294967295u` and `p + 4294967295u` are `out-of-bounds`; the operand is not read as -1 (`s1_sub_bigunsigned_bad`, `s1_add_bigunsigned_bad`).
  - `p - LLONG_MIN` is `out-of-bounds` with no negation overflow (`s1_sub_llmin_bad`).
  - Unsigned `k` on a parameter: `s1_param_sub_ok`, `_wrongval`, `_bad`.
  - A member is `0 - i` in its own block (`s2_member_before_bad`, `s2_member_sub_ok`/`_bad`, `t_arrmember_copy_sub_ok.c23.vpr` 146 to 148).
  - Rows: `s2_row_before_bad`, `rp_rowparam_before`, `rm_member_matrix_before`, `rg_global_matrix_before`.
- **`a + i` over a named array, a member array and a row: holds.**
  - A named array draws only the bound row (`f_gaddr`; `s2_named_past_bad`, `_before_bad`, `_valpast_bad`).
  - A member array is bounded by its member block: `*(s.b + 3)` does not read `y`, and `*(s.b - 1)` does not read `x` (`s2_member_*`, `g_member`, `g_member_past`, `s2_member_ptr_*`).
  - `*(m[0] + 3)` does not reach `m[1][0]` for a local, a parameter, a global or a member matrix (`s2_row_cross_bad`, `rp_rowparam_past`, `rg_global_matrix_past`, `rm_member_matrix_past`). Positives: `s2_row_ok`, `_sub_ok`, `_write_ok`, `rp_rowparam_ok` (with `_okbad` failing), `rm_member_matrix_ok`.
  - `m + 1` and `&a + 1` (pointers to arrays) are refused (`s2_matrix_plus_rej`, `p_arrptr_*`).
- **Nothing new accepted in an annotation, a `pure` body or a quantifier's function: holds.** All 41 probes were rejected; they are listed in the next bullet group.
  - Contracts: `r_req_*`, `r_ens_*`, `r_measure_fn`.
  - Loop clauses and checks: `r_inv_*`, `r_measure_diff`, `r_check_*`.
  - Bodies: `r_pure_body_*`, `r2_forall_fn_deref`/`_order`/`_diff`.
  - Pointer arguments of a quantifier or a `pure` application whose callee does not read through them: `r2_forall_arg_*`, `r_pure_arg_*`.
  - Atoms: `owns(*(p + 1))`, `owns_range(p + 1, 2)`, `owns_block(p + 1)`, `live(p - 1)`, `reads_range(p, e - p)`, an invariant atom (`a_*`).
  - `owning(n)` count: `a_owning_n_diff2` is the only evidence. `a_old_diff` and the first `a_owning_n_diff` died in the front end; `a_owning_n_add2` has no pointer arithmetic.
- **Trap 1: holds.**
  - Read: `check.cpp:5700-5709` refuses a pointer operand of arithmetic by name; `lower.cpp:14255-14266` makes it an internal error, not a null dereference.
  - Ran: the self-test gives 0 problems.
  - Not reproduced: the mutation (guard removed gives SIGSEGV).
- **Texts in source terms: holds except finding 1 and note 7.** Examples: "subtracts `q` from `p`, which may not point into one object" and "compares `q` and `e` for order, which may not point into one object".
- **The C++ branch: holds.** Both modes require `p != null` ("null-dereference: adds to `p`, which may be null"). Question 468's conditional form is not built.
- **`==` and `!=` rows untouched: holds.**
  - Read: only the `!equality` branch of `comparison()` changed (`encode.cpp:12940-12961`), and the new lowering branches exclude `Eq` and `Ne`.
  - Probes: `e_eq_ok`/`_bad`, `e_eq_sub_ok`/`_bad`, `e_eq_onepast_other` (`pointer-comparison`).
  - Not reproduced: the claimed byte identity of old outputs.
- **`p + i` on a structure pointer reaches no internal error but question 343's: holds, with the two exit-3 cases above** (finding 3 and the q343 case).
  - Passing or returning `p + 1` verifies, with and without array members (`t_struct_call_q343`, `t_struct_ret_q343`, `t2_q343_arrmember_call` and its subscript twin).
  - Wrong twins fail: `t2_struct_call_bad`, `t2_struct_call_val`, `t_struct_past_read_bad`.

## The advisor's six additions
1. **Every place that rebuilds or compares an ElemAddr is form-aware: holds for code. The consumer table is complete for code-reachable readers.**
   - The `stable()` fix works at C level: `t_copy_sub_ok`/`_bad`, `t_copy_sub_param_ok`/`_bad`, `t_store_sub_ok`/`_bad`, `t_member_sub_ok`/`_bad`, `t2_copy_iplusp`, `t_arrmember_copy_sub_ok`/`_bad` (finding 2 is the lint side).
   - Rebuilds: of the 18 `b_.elem_addr` calls in `encode.cpp`, only line 23384 rebuilds an existing node, and it passes the form. `src/vir` and `src/viper` rebuild none.
   - Comparisons:
     - the encoder's `same_pure_expr` only adds rejections;
     - `vir::same_pure_expr` has no ElemAddr case;
     - the lowering's `same_member_chain`, `same_elem_base` and `same_row_root` compare `->b` without the form. They are contract-only and unreachable because `check.cpp` refuses forms in contracts. Hardening note.
   - Counts (code occurrences of `Kind::ElemAddr`): `lower.cpp` 34, `check.cpp` 35, `vir.cpp` 9, `encode.cpp` 18. il-analyst-2's 45/48/9 includes comments.
   - I read every site in `lower.cpp`, `vir.cpp` and `encode.cpp`. In `check.cpp` I read `expr()`, `elem_key`, `object_of`, `row_whole_argument` and `struct_store_leaves`. Its `forall_*`, `marked_reads`, `contract_*` and `through_element_pointer` sites are annotation-only and **not determined** in detail.
   - Missing from the table but harmless: `elem_array_var`/`writes_in` (they read the base only; `r2_inv_named_write` fails correctly) and `key_of_addr` (a fresh key for any ElemAddr).
2. **The `deref` backstop: holds, not determined exhaustively.**
   - In the real pipeline `check.cpp` refuses forms in every annotation Ctx before lowering, so only Raw self-test cases reach the backstop.
   - Its chain walk covers ElemAddr, MemberAddr and ReportAt. A Deref in the middle is lowered again through `deref`, so the backstop still runs on it.
   - `elem_addr` has its own backstop. `lb_chain` honours `Sub`, and `copy_relation` and `row_base` stop at a `Sub` element.
3. **The gates: holds.** In annotations there are three stops: the encoder (exercised by my probes), `check.cpp` (self-test plus reading), and the lowering (reading). The pointer-argument guards refuse `p + 1` even when the callee does not read through it (`r_pure_arg_add`, `r2_forall_arg_add`).
4. **The pointee test: holds.**
   - `void *` through a typedef with `const` reaches the test (`p_void_typedef_add`).
   - Difference and sum on `void *` (C), the function-pointer difference (C), and arithmetic on pointers to arrays are refused.
   - An ordering is refused at the operand's type.
   - The backstop is `accepted_pointer` (`check.cpp:340-355`).
5. **Sequencing over a `Sub` element (`*(q - 1) + (a[0] = 5)`): holds.**
   - 13 must-fail probes report `unsequenced` through the lowering's place-inequality row: local, named, member, row, global, parameter, structure element, store, two writes.
   - The `Add` forms are `unsequenced_modification`; `q_seq_sub_local_ok` verifies.
6. **Folded integer forms stay rejected: holds.**
   - Rejected: `&ga[1] < &ga[2]`, `&ga[3] - ga`, `&gs.x < &gs.y`, `case`, `0 && …`; C's local `&a[3] - &a[1]` and `(a + 3) - a`, which verify in C++ with failing wrong twins.
   - See note 5 for `return ga + 2`.

## What I reproduced and what I did not
- **Reproduced:**
  - the VIR self-test, "3674 lowering / 627 rejection / 0 problems";
  - the 30 `e2a_*` lowering cases, `run_tests.py --expect-passed 30`: 30 passed;
  - edg-backend-6's outcomes, through the harness and with the same reasons;
  - the lint on Part A rows, except finding 2;
  - edg-backend-3's integer-fold reading;
  - Viper row order.
- **Pins:** keyword-selected set only (141 files, 307 PASS / 62 FAIL). No outcome changed outside Flips A and the Part A and B pins written ahead. The Commit-1 staging pins pass. "Pass" for the other `ptr_arith` negatives (`add_bounds`, `sub_before_start`, `add_after_free`, `deref_one_past_pointer`, `order_two_objects`, `global_add_past_end`, `member_past_eq_other`, `reject_folded`, `reject_int_minus_ptr.cpp`) is inferred from their absence in the FAIL list; I had not printed their PASS lines before the lane was removed.
- **Not reproduced:**
  - the full `rejections.py` run;
  - the regen and `vprdiff` byte identity (7643 files);
  - the 3644 old self-test files' identity;
  - all mutations;
  - S51's timing;
  - edg-backend-3's row 4 (note 5).

## What I did not read
- Records 0037 items 7 and 12, 0039 item 3, and 0028 items 11, 12 and 16.
- Plan sections other than 5.1, 7 (partly), 8 and 11.
- In `lower.cpp`, past their entry: `inv_elem`, `contract_read`, `fq_loop_read`.
- In `check.cpp`: `forall_shape`, `marked_reads` and `through_element_pointer`.
- `selftest_cases40.inc` beyond the two cases quoted.

Misnamed probes: `s2_row_write_bad` and `cu_incr_add_bad` are correct programs and rightly verify; `cu_incr_add_bad2` is the real wrong twin and fails. My expectations in `s2_global_const`, `f_gaddr_deref` (the global's values are unknown in `f`) and `r2_inv_addr_elem` (`s` is not in the invariant) were wrong; they are not findings.
