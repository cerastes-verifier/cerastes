# test-mutator report 5 (Task 5: additions to Parts A and B, record 0065 as amended, questions 474 to 476), M4.5e2 session 1, 2026-12-02
Base b1344a78. **No new test was run through the verifier.** No Flips applied; no existing tracked file changed. Runs (lane `work`, capped table): the frozen-binary measurement of the three folded programs, both modes; `--check-headers` over the changed files (every flagged header is a dangling twin only); the native compile of the two changed positives (8 of 8 clean, rc=0, clang-21 and gcc-16, both modes, `-Wall -Wextra -Werror`). Script: build/m4.5e2/s0/mk_task5.py.USED-DO-NOT-RERUN (never run again; each `@ L<n>` recomputed from its `// <- here` marker).

## Files and the cap
- Part A: **31 files, one beyond the cap of 30**: the new file tests/memory/negative/ptr_arith_reject_folded.c (item 2 asked for one pin file; I did not fold it into ptr_arith_reject_shapes.c, whose subject is the compiler-warned shapes). Everything else is functions added to existing new files. If you want the cap kept, say so and I move its three functions into ptr_arith_reject_shapes.c (the rows are the same tag in both modes).
- Part B: 15 files (cap 26), no new file.
- Changed (all untracked new files of mine): positives ptr_arith_global.c (+`address_constant`, `through_constant`), ptr_arith_deref_forms.c (+`distinct_cells`); negatives ptr_arith_global_add_past_end.c (+`constant_past_end`), ptr_arith_diff_two_objects.c (+`globals`, and two statics g, h), ptr_arith_order_two_objects.c (+`globals`, two statics), ptr_arith_reject_shapes.c (+4 row-parameter functions), ptr_arith_deref_add_one_past.c (+`same_element`), ptr_step_reject_strict_uninit.c (+2 functions), and the new ptr_arith_reject_folded.c. The `Pins:` lines of the changed files say what was added.

## (1) Address constants in code, and two different globals
- Positive (ptr_arith_global.c): `int *address_constant(void) { return g + 2; }` and `through_constant` (`int *q = g + 2; return *q;` under `owns(g)`, `r == g[2]`); both `verified`, `native-ok`, `c23, c++20`.
- Twin: ptr_arith_global_add_past_end.c `constant_past_end`: `return g + 5;` on four elements: `error out-of-bounds @ L19` (the first row of that file, `plus`, is still `@ L14`).
- `&g - &h` (ptr_arith_diff_two_objects.c `globals`) and `&g < &h` (ptr_arith_order_two_objects.c `globals`) over two different `static int` globals: `error pointer-comparison`.

## (2) The folded forms: ptr_arith_reject_folded.c (c23, c++20)
Measured with the frozen binaries (ran: `build/e2-frozen/cerastes verify` on build/m4.5e2/s0/folded/ptr_arith_folded_all.c, both modes; the same three errors in both modes). Rows: `rejected cerastes-unsupported_expression @ L21 [lt]` (`&ga[1] < &ga[2]`, text "taking an address in a contract, an invariant or a measure, or in an expression the compiler folded to a constant"), `@ L26 [diff]` (`&ga[3] - ga`, text "a difference of pointers, p - q (M4.5e2 ...)"), `@ L31 [members]` (`&gs.x < &gs.y`, the address text). Twin ptr_arith_global.c. The Pins: line says Part A may reword the text but not the tag.

## (3) Row parameters (added to ptr_arith_reject_shapes.c, c23 and c++20)
`void row_minus_int(int m[][3], int i) { (void)(m - i); }` `@ L99`; `long row_difference(m1, m2) { return m1 - m2; }` `@ L104`; `int row_order(m1, m2) { return m1 < m2; }` `@ L109`: each `rejected cerastes-unsupported_expression` (the tag is decided at the joined run, as you said); `int row_not_null(int m[][3]) { return m + 1 != NULL; }` `@ L114`: `rejected cerastes-array_address_null_test`.

## (4) Part B: a stepped ref_to_uninit local under --strict-init (ptr_step_reject_strict_uninit.c)
`stepped_marked_local`: `CERASTES_UNINIT int x; CERASTES_REF_TO_UNINIT int *q = &x; q++;` `@ L36`, and `stepped_marked_local_add` (`q += 1;`) `@ L45`: each `rejected cerastes-uninit_ref_initialized` at the update (question 475). The file's first two rows (`stepped_must` @ L21, `stepped_ref` @ L29) moved only by line numbers from the rows registered in report 4 (the file grew).

## (5) Sequencing over a `Sub` element
- Must-fail: ptr_arith_deref_add_one_past.c `same_element`: `int *q = a + 1; return *(q - 1) + (a[0] = 5);` `error unsequenced @ L21` (a read of `a[0]` through `q - 1` beside a write of `a[0]` in one expression: two cells that may be one; the Sequencer keys `*q` by the variable and `a[0]` by the array, so only the path-precise row sees it: this is the gap il-analyst-3 is closing). Mode: both modes, as every existing `error unsequenced` pin is (cerastes treats the operands of `+` as unsequenced in C++ too); your message said "A C twin": if you meant C only, tell me and I change the file's mode list for that one function's file (it shares a mode list with the file's other function, so it would be a split).
- Positive twin: ptr_arith_deref_forms.c `distinct_cells`: the same expression with `a[2] = 5`, `r == 6`, no row (different elements); native-ok.

## Every registered row of the changed negatives (file | rows [function]; written before any run)
| file | rows |
|---|---|
| ptr_arith_global_add_past_end.c | error out-of-bounds @ L14 [plus]; error out-of-bounds @ L19 [constant_past_end] |
| ptr_arith_diff_two_objects.c | error pointer-comparison @ L17 [across]; error pointer-comparison @ L24 [dist]; error pointer-comparison @ L29 [globals] |
| ptr_arith_order_two_objects.c | error pointer-comparison @ L22 [across]; error pointer-comparison @ L28 [members]; error pointer-comparison @ L33 [globals] |
| ptr_arith_reject_shapes.c | rejected array_address_null_test @ L32 [truth], L40 [ne_null], L45 [not_plus]; return_local_address @ L51 [return_plus], L57 [return_addr_plus]; self_comparison @ L62 [self_eq], L67 [self_lt]; unsupported_expression @ L72 [lt_null], L77 [le_null], L82 [null_lt], L87 [lt_zero_cast], L94 [use_pure], L99 [row_minus_int], L104 [row_difference], L109 [row_order]; array_address_null_test @ L114 [row_not_null] |
| ptr_arith_reject_folded.c (new) | rejected unsupported_expression @ L21 [lt]; @ L26 [diff]; @ L31 [members] |
| ptr_step_reject_strict_uninit.c (--strict-init) | rejected uninit_ref_initialized @ L21 [stepped_must]; @ L29 [stepped_ref]; @ L36 [stepped_marked_local]; @ L45 [stepped_marked_local_add] |
| ptr_arith_deref_add_one_past.c | error out-of-bounds @ L13 [past]; error unsequenced @ L21 [same_element] |
Unchanged files keep the rows of reports 3 and 4. The only moved rows are the line numbers of the rows above in the files that grew (shapes, diff_two_objects, order_two_objects, strict_uninit, deref_add_one_past): every one recomputed from its marker.

## Assumptions the first run may correct (question 160)
1. `g + 2` as a returned value and as a local's initializer is accepted once Part A opens `const_depth <= addr_const`; `g + 5` is `out-of-bounds` from its original expression `&g[5]`.
2. `&g - &h` and `&g < &h` of two scalar `static int` globals are not folded (record item 2): the encoder's `PtrDiff` and ordering rows give `pointer-comparison` (two different global blocks).
3. `(void)(m - i);` of a row parameter parses to a `psubtract` over a row pointer, reaches the encoder and is rejected there; `m1 - m2` is a `pdiff` of two row pointers (type `long`).
4. `*(q - 1) + (a[0] = 5)` is `unsequenced` (a path-precise row), not accepted; if the Sequencer already keys `q - 1` as `a[-1 + 1]` the row is the same.
5. The stepped marked local's `q++` is reported by the encoder at the update line, before any bound row (the pointer is `&x` of a scalar, one past on the step).

## Pending (not touched)
Flips A and Flips P test changes; retiring the staging pins reject_ptr_step_*.c; running any new test (waiting for the joined build and held builds); Part C.
