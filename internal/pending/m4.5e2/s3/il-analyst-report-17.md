# il-analyst report 17 (M4.5e2 session 3, audit round C-c fixes)

All runs "local" (this workstation): build `flock build/m4.5e2/build.lock cmake --build build/cmake -j 8`; self-test `build/cerastes-vir-selftest <dir>`; Silicon `CERASTES_JOBS=1 python3 scripts/run_tests.py -v -j 1 <dir>` (single files, unlocked); C probes `build/cerastes verify <file> --std=c23|c++20` in the session worktree; "before" probes use the lane's e2-j42 binary `.../m4.5e2-s3-local/build/cerastes` (run only, with TMPDIR in my worktree). `uptime` after the Silicon run: load 2.8.

## 1. Snapshot refs/tmp/e2-il75 (c9cb5a71), five conditions
- (a) build ok; `scripts/format.sh --check`: "99 files conform"; selftest_cases43.inc (untracked) formatted by hand with the pinned clang-format.
- (b) self-test: "4082 lowering cases written to build/e2s17-f/vir, 708 rejection cases checked, 0 problems" (il74: 4080/698; +4 lc, +10 rc, -2 lc removed).
- (c) Silicon, 4 new lowering cases: e2c4b_clause_unindexed_bare_ok, e2c4b_clause_value_at_offset_ok, e2c4b_clause_value_at_offset_fail, e2cc_offset_symbolic_ok: "4 passed, 0 failed" (build/e2s17-k2.log).
- (d) vs the local baseline `.../m4.5e2-s3-local/build/e2s3-base/vir` (7,476 files), `diff -rq` into build/e2s17-d2.txt: differ 0, only-in-base 0, only-in-new 688 (684 of il74 - 4 files of the removed struct cases + 8 files of 4 new lc).
- (e) mutations (check.cpp, each restored; build/e2s17-mut.log, -mut2.log): X1 rule off -> the 5 rc e2c4b_rej_clause_unindexed_* fail; X1 no formal substitution -> the same 5; `read_not_indexed_by_bound` always false -> those 5 and the older e2c4_rej_read_not_indexed (6); V1 rule off -> the 5 e2cc_offset_*_refused fail; `constants_only` without Convert -> int128 and enumerator cases (2); without Binary -> all 5. Table rows added to build/m4.5e2/il/c3-mutations.md.

## 2. Item 1, X1 (blocking): fixed, fail closed
check.cpp `apply()`, after the argument loop: for each quantified clause of the callee's `requires`, `clause_unindexed_read` walks the clause body; it refuses a read of the pointer that the bound variable does not index (`*a`, `a[0]`) when the quantifier's argument, after the callee's Formal is replaced by the application's argument, is `p + c` / `&p[c]`. The refusal is at the APPLICATION (e.loc), text names the callee, the clause's line, the rule and M8 ("the application of 'minfirst' passes a pointer at an offset ... to the quantified clause of its `requires` at line 4, which reads the pointer other than at the bound variable's index (`*a`, `a[0]`) ..."). The predicate shared with `forall_shape` is `read_not_indexed_by_bound(addr, bound_id)` (forall_shape's rule-2 branch now calls it). `fq_resolve`'s backstop stays; its comment names `forall_shape` and `apply`.
C probes (both modes): auditor's b5a (contract), b5b (check), b5d (loop invariant): each now exactly one error at the application line (was exit 3); b5e (bare) verifies; b5f: `same` fine, `differ` fails `precondition` at L6 (as before). Mine (build/m4.5e2/il/c6/p/): `*a` callee (x1_deref) refused; `&p[1]` spelling refused (x1_subscript_form, x1_check_array_amp); positives x1_pos_indexed (nonneg clause at `p + 1` in contract, check, invariant) verified; x1_val_check (value use at offsets in a check) verified, x1_val_check_wrong fails `check`-position precondition at the right line; x1_two_classes (callee clause a[i], a[i+1] at `p + 1`): precondition error, no exit 3; n1_inv_bare (bare, invariant): verified.
Rule-by-rule, forall_shape's offset-argument family against `apply()`:
| forall_shape rule | in apply()? |
|---|---|
| L2924 pointer argument at an offset used as a VALUE (`a == b`) | NOT applied, deliberately: b5f (the orchestrator's positive) is exactly this and verifies correctly (equal offset arguments verify, `(p + 1, p)` fails the precondition); x1_val_check/x1_val_check_wrong show the same in a check. `fq_resolve` substitutes the site's argument, so the value is the argument's. Applying the rule would refuse b5f. QUESTION below. |
| L2954 read not indexed by the bound variable, argument at an offset | applied (X1) |
| L2918, L2932, L2938 (loop_site: element address as value, pointer value in a check/loop body, pointer elements in a check) | not offset rules; the callee's body is fixed, a bare argument verifies (b5f shape in a check, n1_inv_bare); pointer elements in a check are refused by 0062 item 4 at the application (x1_ptr_elems_check: unsupported_annotation, no exit 3) |
| L2961 `*p` of an array argument in an invariant/check (non-Local root) | same shape as the X1 refusal at an offset; at a bare argument in an invariant verified (n1_inv_bare) |
| L2967 bad base | `apply`'s own `ok` rule (already there) |
| L2974 in a `check`: read not indexed | NOT in apply: this is N1, the OLDER exit 3 with a BARE argument in a check (b5c: `minfirst(a, 3)`; also on the base build). What it would take: the same `clause_unindexed_read` walk with `in_check` and no offset condition (refuse a callee clause with a read the bound variable does not index at any argument in a `check`). Not fixed: M4.8's list. |
| L2983 index form (two classes) | the callee's own definition is checked where it is written; x1_two_classes gives no exit 3 |

## 3. Item 2, V1: fixed, fail closed
check.cpp range-atom offset block: after the negative-constant rule, `else if (!cv.ok && constants_only(e.c))` refuses at the offset's C line ("built of constants but its value is not one the checker can compute (a shift, a 128-bit operand, an enumerator in an operator in C++): write it as a number or an arithmetic expression of numbers (`2 - 1`) ..."). `constants_only` (new static): every leaf is a `Const`, nodes are exactly the ones `eval_const` reads (ReportAt, ToBool, BoolToInt, Convert, Unary, Binary, Cond); a Formal, Local, Old, Result, Deref or Call anywhere makes it false, so `p + (k - 1)` and `p + (n - n + 1)` stay accepted. `eval_const` is not extended. The element atom `owns(p[...])` is the same code (it is the range of one at that offset): confirmed by probe (v/e_*.c: shift, 128-bit, enumerator refused). A quantifier's and an application's argument refuse every non-`Const` offset node already (A5 confirmed with one probe each: v/q_*.c and v/a_*.c, all spellings refused with N5's text, both modes).
Table (rows are `p + (OFF)` in `owns_range` in requires and ensures with `CERASTES_CHECK(0 == 1)` in the body; "ACC:check" = accepted and the body analysed, the check fails; "vacuous" = accepted and verified whatever the body; before = e2-j42 binary, after = this tree; `enum E { QM = -1, QP = 1, N = 3 }`; build/e2s17-t.txt, probes build/m4.5e2/il/c6/t/):
| OFF | C23 before -> after | C++20 before -> after |
|---|---|---|
| `2 - 1` | ACC:check -> ACC:check | same |
| `true` | ACC:check -> ACC:check | same |
| `k - 1`, `n - n + 1`, `(unsigned char)(0 + 1)` | ACC -> ACC (k - 1: overflow row + check) | same |
| `N - 1`, `N + 0` (positive, enumerator) | ACC:check -> ACC:check (C folds the enumerator) | ACC:check -> **REJECTED** (new text) |
| `QP + 0` | ACC:check -> ACC:check | ACC:check -> **REJECTED** |
| `QM + 0`, `0 - QP` (negative) | REJECTED negative (unchanged) | ACC:**vacuous** -> **REJECTED** |
| `1 << 1` (positive shift) | ACC:check -> **REJECTED** | ACC:check -> **REJECTED** |
| `(__int128)0 + 1` (positive) | ACC:check -> **REJECTED** | same |
| `-1 >> 1`, `-(1 << 3)`, `0 - (1 << 3)`, `(__int128)0 - 1` (negative) | ACC:**vacuous** -> **REJECTED** | same |
| `0u - 1` | ACC: error row `overflow` -> **REJECTED** | same |
| `sizeof(int) - 8` | ACC: row `overflow` -> **REJECTED** | same |
| `-1 << 0` | ACC: row `shift` -> **REJECTED** | same |
| `(unsigned char)(0 - 1)` | ACC: row `conversion` -> **REJECTED** | same |
| `2147483647 + 1` | ACC: rows `check`, `overflow` -> **REJECTED** | same |
| `0 - 1`, `-(2 - 1)`, `1 ? -1 : 0`, `~0`, `3 / -1`, `-5 % 3`, `!0 - 2`, `true - 2`, `(int)sizeof(int) - 8`, `(long)(0 - 1)`, `-1 & -1` | REJECTED negative -> unchanged | same |
So what newly becomes rejected: positive offsets the evaluator cannot compute (C++ enumerators in an operator, shifts, 128-bit), and spellings that were reported by an error row (`overflow`, `shift`, `conversion`). The spec of a function using them was never sound to rely on (the checker cannot say the offset is non-negative); the record and the user page list them from this table. Rejection cases (self-test): e2cc_offset_{shift,negated_shift,int128,enumerator_in_operator,element_atom_shift}_refused; positive e2cc_offset_symbolic_ok (`p + (k - 1)`, 1 <= k <= 2) verified in Silicon.

## 4. Item 3, N5 text
Both texts (quantifier argument; application argument) now read "... at an offset that is not written as an integer constant (a number or a named constant, as in `p + 1`; not `p + k`, `p + (2 - 1)` or `p + true`: record 0065 item 10, `p + c` with a constant `c`; a variable offset is M8)". What is accepted is unchanged (v/q_*, v/a_* tables: same outcomes). The two needles in my rc cases (e2c4_rej_variable_offset, e2c4b_rej_apply_variable_offset) are now "not written as an integer constant". tests/ pins check categories and lines only; ptr_spec_reject_argument_variable_offset.c quotes the old text in a comment (not mine).

## 5. Item 4 (table) and item 5 (encoding.md)
c3-mutations.md: X3a, X3b-1, X3b-2, M4 now "never verified (auditor; shown by a text mutant, round C-c)"; X-flags, X-type, X-lens-member, G2b, L-in-range stay "(auditor; not run)"; summary lines updated; C-c rows appended. internal/encoding.md: L218 (position rule) re-worded to what check.cpp does (accepted in code and in requires/ensures/invariant/check of an ordinary function; refused in a measure, in a `pure` function's contract or body, and in a count, offset, index or trailing quantifier argument); L65: "(a loop invariant admits it since Part D)" re-worded to "and in a loop invariant (record 0062 item 4)". Nothing else in that file.

## 6. (A) e2c4b_noread_struct_check removed (with its vacuity twin), no checker rule added
What check.cpp does with a `pure` function with a structure-pointer parameter: at VIR level it accepts it (instance 15's case passed check and lowered). From C, the ENCODER refuses it when the function is read as a pure function (called/applied): probe build/m4.5e2/il/c6/s/struct_pure.c (`CERASTES_PURE int pick_s(const struct P *a, int i)` applied in a `check`) gives `error #cerastes-pure_function: "pick_s" cannot be read as a pure function: a parameter is not a bool, an integer, an enumeration or a pointer to one of those or to a pointer (a structure: M4.5f1) (decision 0062)` with BOTH the base-era binary (main checkout build, Dec 3 09:11) and this tree: so it was refused from C already at the base. struct_pure_only.c (declared, never used) verifies on both. The case was reachable only through VIR.

## 7. Questions (none blocks)
1. (fail closed? It is the OTHER direction: a deliberate non-refusal) Should `apply()` also refuse a pointer argument at an offset used as a VALUE in the callee's clause (forall_shape L2924's rule)? I did not: it would refuse b5f, which verifies correctly and which you listed as a positive. If yes, the rule is one more `ForallArg` check in `clause_unindexed_read` (a Formal-substituted argument at an offset).
2. C++ `p + (N - 1)` with an unscoped enumerator N is now rejected where it was accepted (C folds N and still accepts it). It is the auditor's fail-closed fix without extending `eval_const`; extending it for enumerators would be the alternative (not done).

Token count: about 140k.
