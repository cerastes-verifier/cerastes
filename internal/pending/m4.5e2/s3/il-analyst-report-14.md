# il-analyst report 14 (M4.5e2 session 3, C4 part 1): the quantifier's pointer argument at an offset (record 0065 item 10)

All runs "local" (this workstation; Silicon through `scripts/run_tests.py -j 8` under build/m4.5e2/local-run.lock; build under build/m4.5e2/build.lock). Load: `uptime` 00:38 load 4.5 before the first Silicon run, 00:47 load 3.1 before the final one (18 after). No commit, no background job left (ps checked: 0). Files touched: src/vir/lower.cpp, src/vir/check.cpp, src/viper/selftest.cpp (one call), src/viper/selftest_cases43.inc, src/viper/selftest_cases32.inc (one re-pointed case), build/m4.5e2/il/c3-mutations.md, files under build/.

**C4 is PARTIAL.** Built and proved: the QUANTIFIER half (contract, `check`, with the two-argument tie). NOT built: the `pure` APPLICATION half, audit finding 1, question 510's global form, the loop-invariant position cases, R3, the structure-pointee rejection case. `no_elem_addr_argument` is still in `apply_node` (and in the file), loud, on purpose (it keeps `apply_site_forall` from handing offset arguments to the application before it is built).

## 0. Snapshot
| ref | content |
|---|---|
| **refs/tmp/e2-il71 (0450f354)** | e2-il70 + C4 part 1. `git show refs/tmp/e2-il71:<file> | cmp - <file>` same for lower.cpp, check.cpp, vir.h, vir.cpp, selftest.cpp, selftest_cases32.inc, selftest_cases43.inc. Next free name e2-il72. `grep -c C3-PENDING src/vir/lower.cpp` = 0. |

## 1. What was built
lower.cpp: `fq_arg_root(arg, &c)` (root and constant offset of `p + c` / `&p[c]`; null for `p - c` or a non-constant: backstop); `Fq` gained `vals` (the argument's value as written), `aoff`, `roots`; `FqClass` gained `ac` (the argument's constant offset). `forall_expr` lowers each pointer argument WHOLE (its own null and bound rows, "out-of-bounds at the argument") and by its ROOT (the class base, in a scratch `Full`). `fq_ival` and `fq_slot_from` read `k.c + k.ac`, so the range is `i = q - offset_of(root) - ac - c` and the tie reads each class's offset. `fq_base_formals` roots offset arguments (a call binds the root formal to a local); `fq_loop_read`, the `f__wf` ghost's formal and the null/liveness/named-array rows use `roots`; `ForallArg` as a value returns `vals`; `fq_resolve` has an internal-error backstop for a read the bound variable does not index under an offset argument.
check.cpp: `forall_arg_root`; `forall_node` refuses, each at its C line: `p - c` ("an element below the pointer is M8"), a non-constant offset ("`p + c` with a constant `c`; a variable offset is M8"), a negative constant (question 512; M8); `forall_shape` tests the base on the ROOT (a contract: a pointer parameter; a check/invariant: a pointer variable that is not address-taken or a named local array), refuses a read the bound variable does not index and a pointer argument used as a value under an offset argument (M8), and its two old texts no longer blame Part C. Not changed: the `check.cpp` texts of the APPLICATION's argument (about L6394, still say "M4.5f1's"/"built by M4.5e2's Part C").

## 2. The tie as emitted (quote)
`e2c4_two_args_p_p1.vpr` (`forall(gt_at, p, p + 1, n - 1)`): `requires forall q0: Int, q1: Int :: { loc(block_of(p_p__0), q0), loc(block_of(p_p__0), q1) } ((... ) && (q1 == ((offset_of(p_p__0) + (q0 - offset_of(p_p__0))) + 1))) ==> ...` (spike: `q1 == off + 1 + (q0 - off - 0)`, same value). `e2c4_two_args_p1_p2.vpr` (`gt_at(p + 1, p + 2, n - 2)`): `q1 == ((offset_of(p_p__0) + ((q0 - offset_of(p_p__0)) - 1)) + 2)`; class 0's range is `(q0 - offset_of(p_p__0)) - 1`. For a single class at an offset: `forall q0 :: { loc(block_of(p_p__0), q0) } ((-2147483648) <= ((q0 - offset_of(p_p__0)) - 1)) && ... ` (`e2c4_contract_use.vpr`).
**Two mutations of the tie, both FAIL the false-claim case in Silicon:**
- C4-T1 (class j's argument offset dropped from `fq_slot_from`): `FAIL e2c4_two_args_p_p1_false_fail.vpr` (also `e2c4_two_args_p1_p2.vpr`, `_p1_p2_vacuity.vpr`): 3 passed, 3 failed (build/e2s14-mut.log).
- C4-T0 (the first class's argument offset dropped from the tie only): `FAIL e2c4_two_args_p1_p_false_fail.vpr`: 8 passed, 1 failed (build/e2s14-mut2.log). (The first run of T0 did not compile (a parenthesis in the runner); its output was a stale binary's and was discarded; the second run is the one quoted.)
The false-claim cases are the spike's twin (`ensures result == 0` where the facts give 1: `gt_at(i, a, b)` with the tie dropped becomes `a[i] > a[i]`, an inconsistent requires). Shapes: (p, p+1), (p+1, p), (p+1, p+2).

## 3. The five conditions of e2-il71
(a) `flock build/m4.5e2/build.lock cmake --build build/cmake -j 8`: no error; `scripts/format.sh` then `--check`: "99 files conform" (only my three files changed by it: `find src -mmin -8`).
(b) `build/cerastes-vir-selftest build/e2s14-j/vir` (no SKIP_TEXT): "4000 lowering cases written, 690 rejection cases checked, 0 problems" (e2-il70: 3974/686/0). 11 s local.
(c) the 26 `e2c4_*` verdict files through Silicon on the final build (build/e2s14-k.log): **26 passed, 0 failed** (58 s wall for the set, `-j 8`, local time).
(d) `diff -rq /home/mborland/.../m4.5e2-s3-local/build/e2s3-base/vir build/e2s14-j/vir` (build/e2s14-d.txt): 0 files differ, 0 only-in-base, 524 only-in-new, of the baseline's 7,476. The zero form's text is unchanged by one byte.
(e) mutations: T1, T0, E1, F1 (section 2 and build/m4.5e2/il/c3-mutations.md, section "C4 rows").
Older tests touched: `fql_rej_base_element_address` (cases32; `&a[1]` as a quantifier base is now built, so the rejection case uses `&a[-1]` and expects "at a negative constant offset"); `e2c0b_forall_elem_addr_argument` (a case of "check_program accepts it, backstop only": deleted, the form is built; its role is `e2c4_check_*`).

## 4. Cases by name (selftest_cases43.inc, define_e2c4_cases)
- Contract: `e2c4_contract_use` (+ `_vacuity`), `_contract_below_fail` (returns p[0]: postcondition), `_contract_nofact_fail`.
- Caller: `e2c4_caller_ok` (+ vacuity; a[0] = -1 and the requires holds), `e2c4_caller_fail` (a[2] = -1: `precondition`).
- Ensures at an offset: `e2c4_ensures_fill` (+ vacuity), `e2c4_ensures_fill_below_fail` (`check(a[0] >= 0)` fails).
- Two arguments over one root: `e2c4_two_args_{p_p1,p1_p,p1_p2}` (+ `_vacuity`) and `_false_fail` for each (postcondition).
- `check` position: `e2c4_check_param` (+ vacuity), `_check_param_short_fail` (fact starts at p + 2: check fails), `e2c4_check_array` (+ vacuity; `a + 1` over a named local array), `_check_array_bad_fail`, `_check_array_zero_fail` (`&a[0]` with a[0] = -1).
- Rejections (rc, all in the self-test's 690): `e2c4_rej_sub_argument`, `_rej_variable_offset`, `_rej_negative_offset`, `_rej_read_not_indexed`, `_rej_global_root` (text "pointer argument is not a pointer parameter": a `g + 1` global root in a contract).
Not written: the argument formed outside the object (`out-of-bounds` at the argument: `a + 5` over `int a[4]`), the loop-invariant position, R3, a pointer to structures, an application.

## 5. What stays refused (text, home)
- `p - c`: "`p - c` as the pointer argument of a quantifier (record 0065 item 10: `p + c` and `&p[c]`; an element below the pointer is M8)": M8.
- a variable offset (`p + k`): "a pointer argument of a quantifier at an offset that is not a constant (record 0065 item 10: ...; a variable offset is M8)": **a narrowing of the record ("c reading no memory"); see question 1.**
- a negative constant: "at a negative constant offset (... question 512; M8)": M8 (the encoder refuses it too).
- a read the bound variable does not index under an offset argument, and a pointer argument at an offset used as a value in the body: "(record 0065 item 10 builds the reads the bound variable indexes; M8)" (the unsound-if-built case advisor flagged: a nested `ElemAddr` place could collide with `p[r]`'s key; refused in check.cpp, with an internal-error backstop in `fq_resolve`).
- a global, `static`, member, loaded or result root: the base texts (contract: "pointer parameter"; check/invariant: "pointer variable ... or a named local array"), M8, item 1.
- `&x` of a cell: not an element address (unchanged rule).
- C++'s `&*(p + c)`: not seen by VIR (the encoder peels it; C23 folds it to `p + c`): I saw no VIR difference and did not probe it.
- the forms in a `pure` function's OWN requires/ensures: unchanged (`new_form_rules`), M4.5f1.

## 6. Questions
1. (fail closed) Variable offset in a quantifier argument, `forall(f, p + k, n)`: the record says "c reading no memory"; the class's constant is a `long long`, so I accept constants only and refuse the rest. Supporting a parameter `k` means an E-valued class offset in `fq_ival`/`fq_slot_from` and the tie. Recommend: keep the constant-only rule and say so in record 0065 item 10 unless a port needs `p + k`.
2. (fail closed) C4's application half and findings are not built; the encoder (gate open) builds the top node for them whether or not the callee reads through it, so the exit 3 of audit finding 1 remains in `apply_node` (loud helper) until the next instance.
3. Not verified: `apply_site_forall` now feeds an offset argument of an application into `forall_expr` unprobed (the helper above stops it at `apply_node` before that).

## 7. Mutation table
build/m4.5e2/il/c3-mutations.md, "C4 rows": C4-T1, C4-T0, C4-E1 (Silicon), C4-F1 (loud, named self-test cases), and a "not mutated, read" row for the check-position and Wf formal sites. Not yet any row for the application.

## 8. Token count
About 150k tokens of context used by my own estimate (reading was heavy: lower.cpp's quantifier region, check.cpp's `forall_shape`, the S52 fixtures).
