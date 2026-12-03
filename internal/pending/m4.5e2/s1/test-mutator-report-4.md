# test-mutator report 4 (Task 4: `i < p`, and Part B's tests written ahead), M4.5e2 session 1, 2026-12-02
Base b1344a78 (Commit 1). **No new test was run through the verifier.** Nothing existing was changed (no Flips applied). Runs made, lane `work` (capped table): one `--check-headers` over the Part B files copied to build/s0/partb (10 headers ok; the other 5 flagged only as dangling twins: ptr_step_local/store.c are new files, not in the lane's tree), and the native compile of the 8 positives (32 of 32 clean, rc=0, clang-21 and gcc-16, both modes, `-Wall -Wextra -Werror -U__CERASTES__`; build/m4.5e2/s0/native-partb.tsv; the first compile found a missing `<stddef.h>` in two files and an unused-but-set `q`, fixed before this report). Not run: anything in another lane, anything on the Mac, `run_tests.py` over a new file.

## (a) `i < p`: merged, but NOT into ptr_arith_reject_pointee.c
Under `cerastes verify` C gets `--diag_error=42` (src/driver/verify_main.cpp 566), so `i < p` is an EDG error there (in C++ it is an error anyway), and an EDG error stops the back end: in ptr_arith_reject_pointee.c it would hide that file's four encoder rows (README: "a test cannot expect an EDG error and a back-end diagnostic together"). So I put it where the other EDG-error row is: ptr_arith_reject_int_minus_ptr.c and .cpp became `rejected` tests (the verify run, EDG tags; the front-end harness run of a `frontend-error` test does not carry verify's options, where #42 is only a discretionary warning in C) holding two functions each:
- ptr_arith_reject_int_minus_ptr.c (c23): `rejected expr_not_arithmetic @ L11` (`i - p`), `rejected incompatible_operands @ L16` (`i < p`).
- ptr_arith_reject_int_minus_ptr.cpp (c++20): `rejected expr_not_arithmetic_or_unscoped_enum @ L11`, `rejected incompatible_operands @ L16`.
The file count stays 30. EDG reports every error of a file, so both rows should print; the joined run decides (question 160), including whether `incompatible_operands` is the printed tag of #42 (read from err_codes.h: `ec_incompatible_operands = 42`).
Script: build/m4.5e2/s0/mk_parta3.py.USED-DO-NOT-RERUN.

## (b) Part B: 15 files (cap 26): 8 positives in tests/memory/, 7 negatives in tests/memory/negative/
All rows were written into the files by a generator before any run (build/m4.5e2/s0/mk_partb.py.USED-DO-NOT-RERUN, never run again; it also lists the by-hand post-fix as a comment). Each `@ L<n>` is its `// <- here` marker's line; one function per expected error. The array is `{1, 2, 3}` throughout, so a form's value is the element it lands on.

### Form x target matrix (the six forms `p++`, `++p`, `p--`, `--p`, `p += 2`, `p -= 2`; each function reads back through the stepped pointer)
| target (P86 (a)) | positive file [functions] | twin that fails for one reason |
|---|---|---|
| a pointer local (a Viper variable) | ptr_step_local.c [inc_post, inc_pre, dec_post, dec_pre, add, sub, post_value, pre_value] | ptr_step_bounds.c [local_past, local_before, local_add_far, local_sub_far] out-of-bounds; ptr_step_value_wrong.c [six forms, post_value_wrong, pre_value_wrong] postcondition |
| a parameter's copy under owns_range(p, n) | ptr_step_param.c [the six] (ensures `r == p[k]` of the unchanged formal) | bounds.c [param_past]; value_wrong.c [param_wrong] |
| a cell, through `*pp`: `(*pp)++`, `++(*pp)`, `(*pp)--`, `--(*pp)`, `*pp += 2`, `*pp -= 2` | ptr_step_cell.c [pp_*] | bounds.c [cell_past]; value_wrong.c [pp_wrong] |
| an address-taken local, by name | ptr_step_cell.c [taken_*] | bounds.c [taken_past]; value_wrong.c [taken_wrong] |
| a member through a pointer, `ps->p` | ptr_step_member.c [ps_*] | bounds.c [member_ps_past]; value_wrong.c [ps_wrong] |
| a local structure's leaf, `s.p` | ptr_step_member.c [s_*] | bounds.c [member_s_past]; value_wrong.c [s_wrong] |
| a global pointer, `gp` (set to a global array, contract `owns(gp) && owns(garr)`) | ptr_step_global.c [the six] | bounds.c [global_past]; value_wrong.c [global_wrong] |
| an element of an array of pointers, `ps[1]` | ptr_step_element.c [the six] | bounds.c [element_past]; value_wrong.c [element_wrong] |
| `*p++ = v` (parameter under a range) and `*q++ = *p++` (two local arrays) | ptr_step_store.c [fill, copy] | value_wrong.c [fill_wrong, copy_wrong] postcondition |
| a loop walking a local array, `q == &a[i]` in its invariant | ptr_step_loop.c [walk, fill_ok] | bounds.c [loop_past] permission (the write through the one-past pointer) |
| an owning pointer stepped | (twin owning_local_free.c, existing) | ptr_step_owning.c [stepped_owner] permission |
| a stepped must_init and ref_to_uninit parameter passed on, `--strict-init` | (twin init_strict_ok.c, existing) | ptr_step_reject_strict_uninit.c [stepped_must, stepped_ref] |
| the unsequenced pairs | (twin ptr_step_store.c) | ptr_step_reject_unsequenced.c [store_read, self_assign, sum] |
| `bool += p` (C++) | (twin ptr_step_local.c) | ptr_step_reject_bool.cpp [flip] |
| `vp++`, `vp += 1` on `void *`, `fp++` (C) | (twin ptr_step_local.c) | ptr_step_reject_pointee.c [void_inc, void_add, fn_inc] |

### Registered rows (written before any run)
Positives (each `// expect: verified`, `// expect: native-ok`, `// mode: c23, c++20`): ptr_step_local.c, ptr_step_param.c, ptr_step_cell.c, ptr_step_member.c, ptr_step_global.c, ptr_step_element.c, ptr_step_store.c, ptr_step_loop.c.

Negatives (file | mode | rows [function] | twin):
| file | mode | rows | twin |
|---|---|---|---|
| ptr_step_bounds.c | c23, c++20 | out-of-bounds @ L32 [local_past]; out-of-bounds @ L41 [local_before]; out-of-bounds @ L51 [local_add_far]; out-of-bounds @ L61 [local_sub_far]; out-of-bounds @ L70 [param_past]; out-of-bounds @ L80 [cell_past]; out-of-bounds @ L90 [taken_past]; out-of-bounds @ L101 [member_ps_past]; out-of-bounds @ L111 [member_s_past]; out-of-bounds @ L120 [global_past]; out-of-bounds @ L130 [element_past]; permission @ L145 [loop_past] | ptr_step_local.c |
| ptr_step_owning.c | c23, c++20 | permission @ L17 [stepped_owner] | owning_local_free.c |
| ptr_step_reject_bool.cpp | c++20 | rej unsupported_expression @ L10 [flip] | ptr_step_local.c |
| ptr_step_reject_pointee.c | c23 | rej unsupported_expression @ L14 [void_inc]; rej unsupported_expression @ L20 [void_add]; rej unsupported_expression @ L26 [fn_inc] | ptr_step_local.c |
| ptr_step_reject_strict_uninit.c | c23, c++20 (verify-options: --strict-init) | rej uninit_ref_initialized @ L19 [stepped_must]; rej uninit_ref_initialized @ L27 [stepped_ref] | init_strict_ok.c |
| ptr_step_reject_unsequenced.c | c23, c++20 | rej unsequenced_modification @ L12 [store_read]; rej unsequenced_modification @ L18 [self_assign]; rej unsequenced_modification @ L25 [sum] | ptr_step_store.c |
| ptr_step_value_wrong.c | c23, c++20 | postcondition @ L38 [inc_post_wrong]; postcondition @ L47 [inc_pre_wrong]; postcondition @ L56 [dec_post_wrong]; postcondition @ L65 [dec_pre_wrong]; postcondition @ L74 [add_wrong]; postcondition @ L83 [sub_wrong]; postcondition @ L92 [post_value_wrong]; postcondition @ L101 [pre_value_wrong]; postcondition @ L110 [param_wrong]; postcondition @ L120 [pp_wrong]; postcondition @ L130 [taken_wrong]; postcondition @ L141 [ps_wrong]; postcondition @ L151 [s_wrong]; postcondition @ L160 [global_wrong]; postcondition @ L170 [element_wrong]; postcondition @ L180 [fill_wrong]; postcondition @ L192 [copy_wrong] | ptr_step_local.c |

### What each negative pins
- bounds: stepping once too many is `out-of-bounds` at the update, for 11 functions on 8 targets (local after one past, before the start, `+=` and `-=` with an operand that can overshoot); the 12th row is a loop that writes through the one-past pointer: `permission` at the write.
- value_wrong: one wrong claim per function at the return (`postcondition`): an off-by-one for each of the six forms on a local, the postfix value claimed as the new pointer's (4 where it is 3) and the prefix value as the old one's, one wrong claim on every other target, and `fill` and `copy`.
- owning: `p++` on a `CERASTES_OWNING` pointer holding a one-int heap block: `permission` at the update (item 6: the owner's value row).
- strict_uninit: `--strict-init`; a stepped must_init parameter and a stepped ref_to_uninit parameter passed on to a must_init parameter: `uninit_ref_initialized` at the call (trap 6: the update is an Assign, visible to `assigned_params`).
- reject_unsequenced: `*p++ = *p`, `p = p++`, `*q++ + *q` (item 6; cells c03, c28, c26: GCC `-Wsequence-point` at -Wall in both modes, clang `-Wunsequenced` in C).
- reject_bool.cpp: `b += p`, `bool` target: unsupported_expression (question 472).
- reject_pointee.c (c23): `vp++`, `vp += 1` on `void *`, `fp++` on a function pointer (item 6, P86 (a) R-a1): unsupported_expression.

### Assumptions the first run may correct (written ahead; question 160)
1. A cell target `(*pp)++` and an address-taken local `q++` with `&q` taken are the same cell (`StoreE`/`Store`): `return *q` reads the stepped value.
2. A parameter's copy: `p = p + 2;` (Part A's value) then `p--`; `ensures r == p[k]` on the unchanged formal; the range atom frames the read through the moved copy.
3. The global-pointer positives need `owns(gp) && owns(garr)` and `r == garr[k]` (the array's values are not known through `owns(garr)`); `gp = garr + 2` is Part A's global form; a global pointer to a global array may need more (a false alarm would be reported, not a wrong answer).
4. `struct S s; s.p = a;` leaves no other member to initialise; `ps->p++` reaches `Store` with the structure's leaf cell.
5. `*q++ = *p++` over two distinct local pointers is not reported as unsequenced (record item 6: "accepted"); `*p++ = *p` is, and those three have no `verified` twin in one function.
6. The loop twin: at i == 2 == n the body writes `*q` with `q == &a[2]` (one past the two elements): the first failing row is `permission`; the invariant is stated for i <= 2 only and the write fails before the back edge.
7. `postcondition` is reported at the `return` line of each function (as negative/array_one_past_*.c's neighbours are); `fill_wrong` and `copy_wrong` fail for the wrong claim alone.
8. The owning twin: the update's row order puts the owner's value row first: `permission` at `p++`, not a `leak` later (a path stops at its first failing row).
9. ptr_step_reject_strict_uninit.c: the rejection is at the call that passes the stepped parameter on (as reject_strict_reassigned_param.c's is), not at the step.

## The two staging pins that retire with Part B (Flips B; NOT deleted)
- tests/memory/negative/reject_ptr_step_incdec.c: `rejected cerastes-unsupported_expression @ L17, L25, L33, L40, L49` (`q++`, `++q`, `q--`, `p++`, `(*pp)++`).
- tests/memory/negative/reject_ptr_step_compound.c: `rejected cerastes-unsupported_expression @ L15, L23, L30` (`q += 1`, `q -= 1`, `p += 1`).
Both were committed in Commit 1 (b1344a78); their programs return as ptr_step_local.c, ptr_step_param.c and ptr_step_cell.c (local, parameter and `*pp`), with ptr_step_bounds.c and ptr_step_value_wrong.c as their twins.

## Not mapped, with the reason
- A pointer local whose address is taken is a "cell"; a pointer parameter whose address is taken (`int **` stepping through a parameter pp) is the `(*pp)++` form on a parameter: not separate (the cell is what matters).
- Stepping a `char *` or a pointer to a structure (`struct P *p; p++`): not written (the structure-pointer step reaches question 343's limit until Part X).
- `p += i` with an unsigned operand, an enumeration or a `bool` operand: covered in Part A's operand_types for `p + u`; the compound forms use `int` constants only here.
- Pending: Flips A and Flips P test changes; the staging pins above; running any new test; Part C.
