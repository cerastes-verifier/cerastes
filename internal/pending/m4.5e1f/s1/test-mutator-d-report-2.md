# test-mutator-d, M4.5e1f s1: report 2 (question 1918 (B): Part D's tests into d2-wt), 2026-12-27T02:06Z

D2 = S/d2-wt/tests. W/tests and S/d-wt not touched after the message. No commit.

## Brought over (14 files; 7 new with `git -C D2 add -N`); port script S/test-mutator-d/port.py
- F4 range_struct_forward_one_more, F5 array_rows_forward_past, F6 ptr_spec_offset_struct_range_short_wrong (as d-wt).
  F7 heldgroup_lend_strcpy_into_range_param_over stays as in W (two `permission @ L16`).
- Reworded headers, only where the range's ELEMENT is a structure or a row: array_rows_param_short,
  matrix_depth3_matrix_pass_past, range_struct_owning_short, range_struct_owns_call_past.
- NOT brought, their ranges are over cells although the names say matrix or struct: matrix_row_pass_past and
  matrix_depth3_row_pass_past (`int *q`), struct_array_decay_past (`int *a`, a member array); likewise
  range_call_* (5), range_owning_{literal,param}_short, ptr_spec_range_offset_neg_k_wrong. All stay as in W.
- In the 7 brought .c files the phrase "an owned range's marked rows stand before its shape row" now reads "the marked
  rows of an owned range of structures, rows or matrices stand before its shape row" (comments only).
- range_struct_offset_forward{,_past}: as d-wt.
- The shape-row tests WERE ALREADY over `struct P` (not over cells): renamed to
  ptr_spec_struct_range_offset_shape{,_neg_k_wrong,_past_wrong}; headers name structures and order D; code and
  `permission @ L27` unchanged. Report 1's runs (d1 and a1, same line) apply to the same code.

## New (Audit D's S1)
- negative/range_struct_later_error_hidden.c: `permission @ L26` only; twin tests/memory/range_struct_owns.c.
- negative/range_later_error_cells.c: `permission @ L22`, `division-by-zero @ L23`; twin tests/memory/range_call_local.c.
- Expect lines written before the first run.
- frozen/a1, both modes, memrun, at most 3 at a time: cells prints L22 permission and L23 division-by-zero (as its
  header); struct prints L26 permission AND L27 division-by-zero (the base order: the second is what order D hides, so
  the struct test does not pass on the base, as intended). 4.3 to 8.7 s. Its one-error expectation is NOT yet run:
  needs Part D's frozen binary.

## Checks
- `run_tests.py --check-headers` in d2-wt: 14355 of 14355, 0 orphan goldens.
- Not run: any of d2-wt's tests on a Part D binary.
