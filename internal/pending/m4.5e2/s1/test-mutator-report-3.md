# test-mutator report 3 (Task 3: the pins' Pins: lines fixed; Part A's tests widened to record 0065 as filed), M4.5e2 session 1, 2026-12-02
Base b9a35f5c. **No new test was run through the verifier.** Nothing existing was changed (no Flips applied). Runs made, all lane `work` (capped table): the front-end measurement of `i - p` (frozen `build/e2-frozen/cerastes-fe.sh` and `build/e2-frozen/cerastes verify`, both modes), two probes of a pointer to an array (frozen `cerastes verify`), one `--check-headers` over the 30 files copied to the lane's build/s0/parta2, and the native compile of the 13 positives (52 of 52 clean, rc=0, clang-21 and gcc-16, both modes, `-Wall -Wextra -Werror -U__CERASTES__`; build/m4.5e2/s0/native-parta2.tsv).

## (a) PINS FIXED (written in the state file)
The `Pins:` lines of the three owns_block staging pins, expect rows untouched, "to confirm" wording gone:
- reject_owns_block_element_contract.c (`owns_block(a[1].q)`, unsupported_annotation @ L14): owns_block of an element's value, M4.8 (item 1's row).
- reject_owns_block_element_loop.c (`owns_block(a[1])`, @ L14): the same, M4.8.
- reject_owns_block_local_object.c (a local array's decay, `&s.q`; @ L20, L34): owns_block of the address of a local object, never the start of an allocation, rejected with no session (item 18, question 471).

## (b) Part A widened: 30 files (the cap), 13 positives and 17 negatives; folded programs in build/
Counting: 29 files before. The two reject files became one (ptr_arith_reject_shapes.c: -1) and ptr_arith_diff_distinct_params.c merged into ptr_arith_diff_two_objects.c (-1), and ptr_arith_reject_pointee.c and the two ptr_arith_reject_int_minus_ptr files were added (+3): 29 - 2 + 3 = 30 files exactly: 13 positives and 17 negatives (add_after_free, add_bounds, add_null, add_param_past, deref_add_one_past, deref_one_past_pointer, diff_two_objects, global_add_past_end, global_past_eq_other.cpp, member_past_eq_other, order_two_objects, reject_int_minus_ptr.c, reject_int_minus_ptr.cpp, reject_pointee, reject_shapes, struct_elem_past_end, sub_before_start). `--check-headers`: 14 headers ok and 16 flagged only as dangling twins (the twins are the new positives, which exist in the worktree but not in the lane's tree); no other header error. The two generator scripts are build/m4.5e2/s0/mk_parta.py.USED-DO-NOT-RERUN and mk_parta2.py.USED-DO-NOT-RERUN (the second also lists, as comments, the three by-hand edits made after it ran); each `@ L<n>` was computed from its `// <- here` marker.

### Files changed or added by Task 3
- Added: tests/memory/negative/ptr_arith_reject_shapes.c (replaces ptr_arith_reject_array_truth.c and ptr_arith_reject_order_null.c, both deleted: they were my own untracked files), ptr_arith_reject_pointee.c, ptr_arith_reject_int_minus_ptr.c, ptr_arith_reject_int_minus_ptr.cpp.
- Deleted (my own untracked file): ptr_arith_diff_distinct_params.c (its function `dist` is now in ptr_arith_diff_two_objects.c).
- Functions added: ptr_arith_add_array.c (`member_elem`, `member_symbolic`, `composed`, and `struct B`), ptr_arith_add_param.c (`row_elem`, `row_step`, `addr_of_deref`), ptr_arith_add_bounds.c (`member_past_end`, `composed_past_end`), ptr_arith_add_param_past.c (`row_past_end`, `rows_past_end`, `addr_of_deref_past_end`), ptr_arith_diff_two_objects.c (`dist`), ptr_arith_order_two_objects.c (`members`: `&s.x < &s.y`).
- Pins: lines widened in add_array, add_param, add_bounds, add_param_past, diff_two_objects and order_two_objects.
- Not in the tree: build/m4.5e2/s0/folded/ptr_arith_folded_global_order.c (`&ga[1] < &ga[2]`), ptr_arith_folded_global_diff.c (`&ga[3] - ga`), ptr_arith_folded_global_members.c (`&gs.x < &gs.y`): the programs, NO expect row and NO header (a file in tests/ without an expect row is not a test), to move into tests/memory/ with rows when edg-backend's read settles the rule (record item 2, "Folded forms").

## Form-to-file map (record 0065 items 1 to 6 and 18; positive [function] / twin negative [function])
| form | positive | twin that fails for one reason |
|---|---|---|
| `a + i`, `i + a` on a named array, one past allowed | ptr_arith_add_array.c [third, past, symbolic, commuted] | ptr_arith_add_bounds.c [past_end, before_start, commuted_past_end] out-of-bounds |
| `s.a + i` on an array member | add_array.c [member_elem, member_symbolic] | add_bounds.c [member_past_end] out-of-bounds |
| `(a + i) + j` | add_array.c [composed] | add_bounds.c [composed_past_end] out-of-bounds |
| `p + i`, `i + p`, `p + n` on a parameter under a range | ptr_arith_add_param.c [third, commuted, one_past], ptr_arith_null_param.c [shift] | ptr_arith_add_param_past.c [past_param] out-of-bounds; ptr_arith_add_null.c [shift] null-dereference |
| `m[i] + j` of a row parameter | add_param.c [row_elem] | add_param_past.c [row_past_end] out-of-bounds |
| `m + i` of a row parameter | add_param.c [row_step] | add_param_past.c [rows_past_end] out-of-bounds |
| `&*(p + i)` | add_param.c [addr_of_deref] | add_param_past.c [addr_of_deref_past_end] out-of-bounds |
| `p + 1` after the object ended | ptr_arith_heap_one_past.c | ptr_arith_add_after_free.c [after_free] lifetime |
| `p - i` signed, unsigned | ptr_arith_sub.c [back, symbolic, round_trip], ptr_arith_operand_types.c [unsigned_sub] | ptr_arith_sub_before_start.c [before, before_unsigned] out-of-bounds |
| `p + u`, `c + a` (char), `a + b` (bool) | ptr_arith_operand_types.c | (the bounds twins above) |
| `(p + i)->m` over two-leaf structures (named array and a range) | ptr_arith_struct_elem.c [second_x, param_x, write_y] | ptr_arith_struct_elem_past_end.c [past_x] out-of-bounds |
| `*(p ± i)` read, write, `*(e - 1)` | ptr_arith_deref_forms.c | ptr_arith_deref_add_one_past.c [past] out-of-bounds; ptr_arith_deref_one_past_pointer.c [past_q] permission |
| address of a member plus one; same-object comparison | ptr_arith_member_address.c | ptr_arith_member_past_eq_other.c [past_member] pointer-comparison (the Flips A program) |
| `g + i` on a global array | ptr_arith_global.c | ptr_arith_global_add_past_end.c [plus] out-of-bounds; ptr_arith_global_past_eq_other.cpp [main] pointer-comparison (c++20, the Flips A program) |
| a + 1, a + i passed to a callee | ptr_arith_call_interior.c | (the callee's atom: no new row) |
| `p - q` of one object | ptr_arith_diff.c [span, locals, param_span] | ptr_arith_diff_two_objects.c [across, dist] pointer-comparison |
| `<`, `<=`, `>`, `>=` of one object, one past allowed | ptr_arith_order.c [lt, le, gt, ge, not_gt, past_order] | ptr_arith_order_two_objects.c [across, members] pointer-comparison (members: item 5's listed gap) |
| the shapes the compilers warn about (rejected) | the twin is ptr_arith_add_array.c | ptr_arith_reject_shapes.c, one row per function (below) |
| `void *` and function-pointer arithmetic and ordering (rejected, C only) | (twin ptr_arith_add_array.c) | ptr_arith_reject_pointee.c [void_add, void_diff, void_lt, fn_add] |
| `i - p` (front end refuses) | (twin ptr_arith_sub.c) | ptr_arith_reject_int_minus_ptr.c and .cpp |
| a pointer to an array that is not a row parameter | no new file: already `unsupported_type` at the declaration in both modes (measured: `int (*q)[3]` as a parameter, a result or a local, probes build/m4.5e2/s0/p3/pa.c and pa2.c), so arithmetic on it is never reached | existing rejection |
| folded global forms | build/m4.5e2/s0/folded/* (no row yet) | waits on edg-backend's read |
Not mapped, with the reason: item 2's C++ `null + 0` and item 4's `null - null` (S51 (b)'s re-timing decides the branch; no row registered); item 3's Flips P message (not written until checkpoint 1's classes: Flips P changes no outcome); item 6 (updates: Part B's tests, not in this task); item 18's `owns_block(&p[i])` and `owns_block(p + i)` rejected at the annotation (H3's: the R2 probe showed today's `unsupported_expression` at `&p[1]` in a requires); `p + i` on a structure pointer passed or returned (question 343, Part X).

## Every registered row (written into the files by the generators before any run; each marker line is the construct's line)
Positives (the 13 of report 2; each `verified`, `native-ok`, `c23, c++20`): ptr_arith_add_array.c, add_param.c, call_interior.c, deref_forms.c, diff.c, global.c, heap_one_past.c, member_address.c, null_param.c, operand_types.c, order.c, struct_elem.c, sub.c.

Negatives (file | mode | rows [function] | twin):
| file | mode | rows | twin |
|---|---|---|---|
| ptr_arith_add_after_free.c | c23, c++20 | error lifetime @ L17 [after_free] | ptr_arith_heap_one_past.c |
| ptr_arith_add_bounds.c | c23, c++20 | error out-of-bounds @ L22 [past_end]; error out-of-bounds @ L31 [before_start]; error out-of-bounds @ L40 [commuted_past_end]; error out-of-bounds @ L49 [member_past_end]; error out-of-bounds @ L58 [composed_past_end] | ptr_arith_add_array.c |
| ptr_arith_add_null.c | c23, c++20 | error null-dereference @ L10 [shift] | ptr_arith_null_param.c |
| ptr_arith_add_param_past.c | c23, c++20 | error out-of-bounds @ L16 [past_param]; error out-of-bounds @ L25 [row_past_end]; error out-of-bounds @ L34 [rows_past_end]; error out-of-bounds @ L43 [addr_of_deref_past_end] | ptr_arith_add_param.c |
| ptr_arith_deref_add_one_past.c | c23, c++20 | error out-of-bounds @ L12 [past] | ptr_arith_deref_forms.c |
| ptr_arith_deref_one_past_pointer.c | c23, c++20 | error permission @ L13 [past_q] | ptr_arith_deref_forms.c |
| ptr_arith_diff_two_objects.c | c23, c++20 | error pointer-comparison @ L13 [across]; error pointer-comparison @ L20 [dist] | ptr_arith_diff.c |
| ptr_arith_global_add_past_end.c | c23, c++20 | error out-of-bounds @ L13 [plus] | ptr_arith_global.c |
| ptr_arith_global_past_eq_other.cpp | c++20 | error pointer-comparison @ L13 [main] | global_unnamed_namespace.cpp |
| ptr_arith_member_past_eq_other.c | c23, c++20 | error pointer-comparison @ L17 [past_member] | ptr_arith_member_address.c |
| ptr_arith_order_two_objects.c | c23, c++20 | error pointer-comparison @ L18 [across]; error pointer-comparison @ L24 [members] | ptr_arith_order.c |
| ptr_arith_reject_int_minus_ptr.c | c23 | frontend-error expr_not_arithmetic @ L10 [minus] | ptr_arith_sub.c |
| ptr_arith_reject_int_minus_ptr.cpp | c++20 | frontend-error expr_not_arithmetic_or_unscoped_enum @ L10 [minus] | ptr_arith_sub.c |
| ptr_arith_reject_pointee.c | c23 | rejected cerastes-unsupported_expression @ L15 [void_add]; rejected cerastes-unsupported_expression @ L20 [void_diff]; rejected cerastes-unsupported_expression @ L25 [void_lt]; rejected cerastes-unsupported_expression @ L30 [fn_add] | ptr_arith_add_array.c |
| ptr_arith_reject_shapes.c | c23, c++20 | rejected cerastes-array_address_null_test @ L28 [truth]; rejected cerastes-array_address_null_test @ L36 [ne_null]; rejected cerastes-array_address_null_test @ L41 [not_plus]; rejected cerastes-return_local_address @ L47 [return_plus]; rejected cerastes-return_local_address @ L53 [return_addr_plus]; rejected cerastes-self_comparison @ L58 [self_eq]; rejected cerastes-self_comparison @ L63 [self_lt]; rejected cerastes-unsupported_expression @ L68 [lt_null]; rejected cerastes-unsupported_expression @ L73 [le_null]; rejected cerastes-unsupported_expression @ L78 [null_lt]; rejected cerastes-unsupported_expression @ L83 [lt_zero_cast]; rejected cerastes-unsupported_expression @ L90 [use_pure] | ptr_arith_add_array.c |
| ptr_arith_struct_elem_past_end.c | c23, c++20 | error out-of-bounds @ L17 [past_x] | ptr_arith_struct_elem.c |
| ptr_arith_sub_before_start.c | c23, c++20 | error out-of-bounds @ L15 [before]; error out-of-bounds @ L25 [before_unsigned] | ptr_arith_sub.c |

Notes on the rows that may need a correction at the first run (question 160), none run yet:
- ptr_arith_reject_shapes.c: the `rejected` rows have no `frontend-warning` rows; EDG may warn on the two returns (`returning_ptr_to_local_variable`, as array_reject_return_element_address.c has it) and on the truth test (a constant-condition warning), and a missing expected warning or an unexpected one fails the run. The last row (`use_pure`, a pure function's application in code with `p + 1` as an argument it does not read through) has the tag of its closest sibling (`unsupported_expression`, forall_reject_base_arithmetic.c); the joined run decides it. `pick` is a one-return pure function with an argument it ignores.
- ptr_arith_reject_pointee.c: the front end's warning #1143-D is discretionary (ignored by the harness); `typedef void fn(void);` function-pointer arithmetic.
- ptr_arith_reject_int_minus_ptr.*: `frontend-error` tests in tests/memory/negative (the existing ones live in tests/annotations/negative); the harness's header check accepted the grammar; whether the directory matters to `rejections.py` (it records frontend-error tests under tests/annotations only) is untested. The tags are EDG's `ec_expr_not_arithmetic` (#32) and `ec_expr_not_arithmetic_or_unscoped_enum` (#2138), read from the active build's err_codes.h.

## The front-end measurement of `i - p` (ran, lane work, frozen binaries; files build/m4.5e2/s0/p3/ip.c, ip_cmp.c)
`long f(int *p, int i) { return i - p; }`:
- C23: `error #32: expression must have arithmetic type` at the operand `p`, line 5, col 14; `cerastes verify` exit 2 with that error alone; `cerastes-fe.sh --c23` also an error.
- C++20: `error #2138: expression must have arithmetic or unscoped enum type`, same place; exit 2.
- So no IL reaches the encoder in either mode. Alongside: `int g(int *p, int i) { return i < p; }` is `warning #42-D` (discretionary) in C23 (the front end accepts it: an ordered comparison of an integer and a pointer reaches the encoder in C) and `error #42` in C++. That C case is the record's "a comparison of a pointer with an integer other than a null constant" (item 1, row 4, M8): it needs a pin, which I did NOT write (the coordinator's list did not name it); one function `i < p` in a C-only file would do: say so and I add it (C only, expected `unsupported_expression`, the joined run decides).
