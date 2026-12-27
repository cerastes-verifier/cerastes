# test-mutator-b, M4.5e1f s1: report 3 (Part D's tests, items 1 to 3), 2026-12-27T00:54Z

All in D = S/d-wt/tests (21 files: 19 changed, 2 new with `git add -N`). W/tests not touched.

## Item 1: flips F4 to F7 (all in memory/negative/)
- F4 range_struct_forward_one_more.c, F5 array_rows_forward_past.c, F6 ptr_spec_offset_struct_range_short_wrong.c (L33, L42),
  F7 heldgroup_lend_strcpy_into_range_param_over.c: the duplicate `expect:` line is gone; `Pins:` says why. A comment line
  stands in its place in the header, so every `@ L<n>` is unchanged. F7 also: the trailing `// <- here x2` -> `// <- here`.
- No other `expect:` line and no golden changed. Not run yet (item 5).

## Item 2: the new pair
- memory/negative/range_struct_offset_forward_past.c (`permission @ L26`) and its twin memory/range_struct_offset_forward.c
  (verified, native-ok). `touch(&p[k], n - k + 1)`, `k < n`.
- First run (00:52Z) failed both files: my draft allowed `k == n`, and `&p[n]` over structures draws
  "passes `&p[k]`, which may point outside the structures this function holds" (a row older than order D; documented,
  doc/.../error-messages.adoc 693). Narrowed to `k < n`, same lines; second run 12 passed, 0 failed.
- That first run also showed what order D does here: one atom row, the member `x` text.

## Item 3: header texts, "shape row fails" -> the first marked row (comments only, line counts kept)
All in memory/negative/: range_call_fwd_one_more, range_call_too_many, range_call_null_positive, range_call_unconstrained,
range_call_count_memory_long, range_owning_literal_short, range_owning_param_short, range_struct_owning_short,
range_struct_owns_call_past, array_rows_param_short, matrix_row_pass_past, matrix_depth3_row_pass_past,
matrix_depth3_matrix_pass_past, struct_array_decay_past, ptr_spec_range_offset_neg_k_wrong (.c each).
Checked against the text d-wt's binary emits (regen_vpr.py, no Silicon; S/test-mutator-b/d-vpr, d-vpr2): at each of these
the marked rows stand first. Unchanged because the shape row still fails: range_call_negative_count, range_call_null_zero
(marked rows vacuous). Unchanged because the atom is a `reads_range`: global_array_range_call_past,
range_call_reads_too_long, const_array_range_arg_past.

## Checks and runs
- `run_tests.py --check-headers` in d-wt: 14349 of 14349 ok, 0 orphan goldens. The new pair compiles with gcc, clang
  (c23), g++, clang++ (c++20), -Werror.
- Prover runs: the pair twice through run_tests.py -j 1 (8 `cerastes verify`), memrun, `pgrep -c java` 7 and 6 before.
- Not run: the flipped and reworded tests (item 5); item 4.
