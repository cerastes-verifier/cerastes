# M4.5e2 session 5: expectation corrections of NEW tests and self-test cases (question 160: once each, after a first run)

No `expect:` line of an existing test was changed. Seven older pins changed their `Pins:` comments only (the five size
pins `reject_malloc_size_{variable,wrong_constant,zero,array}.c` and `reject_calloc_size_count.c`, and
`range_struct_reject_later.c`, `global_array_struct_reject_range.c`: the row closed, their forms are M8's).

## Tests (`expect:` lines and programs; test-mutator reports 4, 5 and 7 in `internal/pending/m4.5e2/s5/reports/`)
- Added `error uninitialized` beside the `permission` row (the n-slot block's elements have no value):
  `heap_array_alias_global_return.c`, `heap_array_alias_global_to_callee.c`, `heap_array_alias_member_return.c`,
  `heap_array_alias_member_to_callee.c`, `heap_array_block_to_one_object.c`; at the closing brace:
  `heap_array_store_owning_global.c`, `heap_array_store_owning_member.c`.
- `heap_array_index_n.c`, `heap_array_zero_count_store.c`: the `permission` line removed (only `out-of-bounds`).
- `heap_array_read_after_free.c`, `heap_array_store_after_free.c`: `permission` -> `lifetime` (the liveness row first).
- `heap_array_not_converted.c`: two lines (`unsupported_type` at the malloc, `unsupported_expression` at the `free`);
  `<stdlib.h>` added.
- `merge_sort_array_leak.c`: replaced by the reduced form (the merge alone, bodiless helpers); `@ L71` -> `@ L52`.
- `heap_array_alias_global_loop.c`: the loop's annotations and `while` on one line; `@ L24` -> `@ L22` (C++ reports the
  loop's entry owner rows at the first attribute).
- Programs only: `heap_array_count_assign.c` (returns `n`), `heap_array_count_volatile_param.c` (`mode: c23`),
  `heap_array_float.c`, `heap_array_interior_into_owner.c` (a null test), `heap_array_borrow.c` (an initialized block,
  a plain range parameter), `merge_sort_array.c` and its twins (a zero-fill loop; plain range parameters: record 0042's
  `ref_to_uninit` read rule refused the first form), the four owning-global tests of the audit batch
  (`(void)(g == NULL);`: C++ warns on `(void)g;`).

## VIR self-test cases (`src/viper/selftest_cases46.inc`, `47.inc`; il-analyst reports 6 to 9: report 6 in `internal/pending/m4.5e2/s5/reports/`)
- Step B's 24 cases, first Silicon run: 12 corrected (programs: an object written before an `owns_block` contract;
  every path frees; the block written before a range call; a null test; a held global; `2 <= n` so the failing row is
  the only error; expectations: `h1_free_then_write` `permission` -> `lifetime`, `h1_free_partial_range` the liveness
  row). Step C: `h1c_free_in_the_loop`, `h1c_invariant_reads_past`, `h1c_copy_from_range_param_past`,
  `h1c_pointer_into_range_param_past`, `h1c_written_site_over_array`, `h1c_owner_array_in_loop`.
- `h1_owner_interior`: its block given the position of its closing brace (`blkc`), so the scope-end leak row has a
  source line (lint; between the audit and the commit).
