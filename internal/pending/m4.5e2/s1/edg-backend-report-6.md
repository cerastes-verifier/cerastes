# edg-backend report 6 (Task 3: Part A's end-to-end probe), 2026-12-02

## 1. What was run
- Composed tree **refs/tmp/e2-a01** (`git commit-tree`, parent b1344a78): `src/vir` and `src/viper` of refs/tmp/e2-il07, `src/backend/encode.cpp` of refs/tmp/e2-edg04 with
  `kPointerArithmetic {true}` (kPointerUpdates stays false), and the 45 untracked `tests/memory/ptr_arith_*.c`, `ptr_step_*.c` and negatives in the tree at that moment
  (the 30 Part A files plus the Part B `ptr_step_*` files the test-mutator had written), added to the tree so they ship (no scp of tests).
- Shipped to lane edg (HEAD 5c93cc21fb), `git status --short` empty, `box_lane.sh build edg --fast` (46 s, no errors). One run of
  `build/cerastes verify <file> --std=<mode> --keep-vpr=build/e2-a01/<stem>.<mode>.vpr` per file and mode (runner: lane `build/e2-a01/run.sh`, local copy
  `build/m4.5e2/edg/a01-run.sh`; the Python-free timing is wall clock of one `cerastes verify`).
- **The test-mutator changed eight shipped files after I composed e2-a01** (`ptr_arith_diff_two_objects.c`, `ptr_arith_reject_shapes.c`, `ptr_arith_deref_forms.c`,
  `ptr_arith_deref_add_one_past.c`, `ptr_arith_global_add_past_end.c`, `ptr_arith_order_two_objects.c`, `ptr_arith_global.c`, `ptr_step_reject_strict_uninit.c`; and
  added `ptr_arith_reject_folded.c`). **Each outcome below is compared against the expect rows the file had in e2-a01** (what was shipped), and where the file changed I say so.

## 2. Outcomes against the registered expect rows (shipped versions)
| File | Mode | Result | Time | Against expect | Kept files (lane edg, `~/cerastes-e1e2/edg/build/e2-a01/`) |
|---|---|---|---|---|---|
| ptr_arith_add_param.c | c23 | rc 2, rejected, L45 `unsupported_expression` | 0.029 s | **DIFFERS** (expects verified) | none (rejected) |
| ptr_arith_add_param.c | c++20 | rc 2, rejected, L45 and **L53** | 0.028 s | **DIFFERS** | none |
| ptr_arith_sub.c | c23, c++20 | verified | 7.6 s, 7.7 s | agree | ptr_arith_sub.{c23,c++20}.vpr and `.vpr.map` |
| ptr_arith_diff.c | c23 | rc 2, rejected, L12 `unsupported_expression` | 0.028 s | **DIFFERS** (expects verified) | none |
| ptr_arith_diff.c | c++20 | verified | 7.5 s | agree | ptr_arith_diff.c++20.vpr(.map) |
| ptr_arith_order.c | c23, c++20 | verified | 8.0 s, 7.9 s | agree | ptr_arith_order.{c23,c++20}.vpr(.map) |
| ptr_arith_struct_elem.c | c23, c++20 | verified | 9.2 s, 9.4 s | agree | ptr_arith_struct_elem.{...}.vpr(.map) |
| ptr_arith_deref_forms.c | c23, c++20 | verified | 7.9 s, 8.3 s | agree (shipped version; the later version adds `distinct_cells`, not run) | ptr_arith_deref_forms.{...}.vpr(.map) |
| negative/ptr_arith_add_bounds.c | c23, c++20 | rc 1: out-of-bounds at L22, L31, L40, L49, L58 (five, in both modes) | 8.8 s, 8.9 s | agree (five rows) | ptr_arith_add_bounds.{...}.vpr(.map) |
| negative/ptr_arith_diff_two_objects.c | c23, c++20 | rc 1: L13 `pointer-comparison`; L20 `pointer-comparison` **and** L20 `overflow` | 8.4 s each | pointer-comparison rows agree; **an extra `overflow` error at L20** | ptr_arith_diff_two_objects.{...}.vpr(.map) |
| negative/ptr_arith_reject_shapes.c | c23, c++20 | rc 2, ONE error: L90 `spec_call_in_code` (a front-end error) | 0.03 s, 0.06 s | **DIFFERS**: the 12 rows are not reached (see 3 (c)) | none |
| negative/ptr_arith_reject_pointee.c | c23 | rc 2, four `unsupported_type` errors at the DECLARATIONS L13, L18, L23, L28 | 0.028 s | **DIFFERS** (expects `unsupported_expression` at L15, L20, L25, L30) | none |

No internal error (exit 3), no crash, no Silicon timeout in any run. The kept `.vpr` and `.map` of the nine verifying or failing runs are in the lane directory above (the
`.out` file beside each holds what the run printed); the whole directory `~/cerastes-e1e2/edg/build/e2-a01/` is untouched by later runs except `summary.txt`
(overwritten by a later run of the shapes probe; the times above are from the first run's console).

## 3. What each difference is (printed lines)
**(a) ptr_arith_add_param.c.** Both modes stop at L45, `return (*(m + i))[0];` in `row_step`:
`error #cerastes-unsupported_expression: an element of an array that is not a local, a global or a `static` local array, ... (a string literal: M4.6, decision 0063 item 1)`.
That is `element_base`'s `array_to_pointer` branch: the decay of `*(m + i)` (a dereference of a row pointer) is not a row `m[i]` (`row_of_decay` wants a subscript node), so the
generic message is given. The record says of a row parameter `m + i` is `&m[i]`, but it does not say that `*(m + i)` (a dereference of a row pointer, then a subscript) is
accepted, and decision 0064 item 13 rejects `*a`/`(*a)[j]` of a row parameter ("not read"). **Not decided by me: the pin `row_step` is either a form the record builds
(then `row_of_decay` must recognise `indirect(padd(row ptr, i))` and the lowering must read it as `m[i]`), or it is not (then the pin must go, or expect a rejection with the
row-parameter text).** Fail closed. In **c++20 only** a second error at L53, `int *e = &*(p + i);` in `addr_of_deref`:
`error #cerastes-unsupported_expression: taking the address of anything but a local variable or a member of a struct is not supported`. C folds `&*(p + i)` to the `padd` (record
item 2, "Folded forms": "C folds `&*(p + i)` to the `padd` (C++ keeps `address_of(indirect(padd))`, which is `&*e`, the same value)"); in C++ the encoder's `address_of` of an
`indirect` over a pointer value is not read. **The record says it is "the same value" but gives no sentence that C++'s form is built; this is a gap in my half (an `address_of`
of an `indirect` of any pointer value as the place address `&*e` = `e`), unsound? No: fail closed. I will build it if the orchestrator confirms the record means it.**
**(b) ptr_arith_diff.c c23.** `span()`: `return &a[3] - &a[1];` is rejected at L12 in C only: `a difference of pointers, `p - q` in an expression the compiler folded to a constant
(decision 0065 item 2)`. **C's front end folds the difference of two addresses inside a LOCAL array to an integer constant too** (the record's "Folded forms" names global
objects only: `&ga[3] - ga`, `&gs.x < &gs.y`), C++ does not fold it (verified, 7.5 s). Under the question 474 ruling ("a folded integer constant over addresses keeps today's
rejection") this is today's behaviour kept, so the pin `ptr_arith_diff.c` (c23, `span`) differs from the ruling and its expectation is the test-mutator's/orchestrator's to settle.
**(c) ptr_arith_reject_shapes.c.** L90 (`return pick(p + 1, 0);`): `pick` is declared `CERASTES_PURE` and a call of a specification function from ordinary code is a **front-end**
error (`#cerastes-spec_call_in_code`, "specification function "pick" cannot be called from ordinary code"), which stops the run before the back end walks the other functions, so none
of the twelve other rows can be observed in that file. To see them I ran a copy of the CURRENT version of the file with the `use_pure` function cut out (scratch file, not a test:
`build/m4.5e2/edg/probe/shapes_nopure.c`, lane `build/e2-a01/probe/`), on the e2-a01 binaries (before Task 3b): **every other row agrees with its registered tag** at its function's
line: `array_address_null_test` (`if (a + 1)`, `p + 1 != NULL`, `!(p + 1)`), `return_local_address` (both returns), `self_comparison` (`p + 1 == p + 1`, `p < p`), `unsupported_expression`
(`p < NULL`, `p <= NULL`, `NULL < p`, `p < (int *)0`: "an ordering comparison of a pointer with a null pointer constant (decision 0065 item 5)"); and the row functions of the new
version: `m - i` and `m1 - m2` were rejected as `unsupported_type` (the Part A text; **changed by Task 3b to `unsupported_expression`, report 7**), `m1 < m2` as
`unsupported_expression` ("a pointer to a row ... used as a value ... a comparison", record 0064 item 13's existing rule), `m + 1 != NULL` as `array_address_null_test`.
**So the pin cannot reach `pick(p + 1, 0)` through the front end: the L90 row is a test defect (a `pure` function cannot be called from code), not an encoder one**; the form that
reaches the encoder's refusal is a `pure` function's application inside an annotation (Part C's refusal in `check`/contract position), as the other pins of the family use.
**(d) ptr_arith_reject_pointee.c.** `void *vp` and `fn *fp` PARAMETERS are rejected at their declarations (`unsupported_type`, "a pointer to void ... is not supported"), before the
arithmetic is reached, so the four rows at L15, L20, L25, L30 do not exist and the pointee test is not exercised by these functions. (The pointee test is exercised by
a cast, `(void *)p + 1`, `(void *)p - (void *)p`: report 4's probes.) Fail closed; the pin needs another shape (or its expect rows are the declarations' lines).
**(e) ptr_arith_diff_two_objects.c, extra row.** L20 is `return p - q;` over two unrelated owned parameters: besides the registered `pointer-comparison` ("subtracts `q` from `p`, which
may not point into one object") the run reports `error: overflow: the difference `p - q` may not fit in `long``. It is the lowering's own row (il-analyst-2's `PtrDiff`
result-range check, not an encoder row); with unrelated offsets it can fail. The pin lists one error at L20; **the rejections tool and the harness list every error of a run against the registered rows, so I take it to differ**; whether
the overflow row is wanted there (it is true: nothing bounds two unrelated blocks' lengths) or the pin should list it is the orchestrator's/test-mutator's call. The same row
does not appear at L13 (`&a[1] - &b[1]`: two named arrays of known length).

## 4. The other facts of the probe worth knowing
- `ptr_arith_diff.c` c++20 and `ptr_arith_order.c` verify, so `p - q`, `p < q`, `e - s` (locals), `(p + n) - p` verify in the pointer-valued position.
- c23 and c++20 give identical outputs for the five negatives that ran in both.
- Times: a verifying test 7.5 to 9.4 s, a failing one 8.4 to 8.9 s (the first-run cost of Silicon/JVM start dominates); rejected files 0.03 s.

## 5. Nothing else changed in the tree
Only the composed snapshot e2-a01 and scratch files under `build/` were made; lane edg is now on refs/tmp/e2-edg05 (Task 3b, report 7).
