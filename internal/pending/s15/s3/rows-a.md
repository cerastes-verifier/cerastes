# S15 session 3, Part A: every KIND of row and the test that fails without it (test-mutator-c, 2026-12-27)

Frozen build `frozen/a1` (tests of `a1-wt`), kept Viper edited at every row of one kind at one position (`test-mutator-c/mut/kinds_a.py`, `round2.py`,
`round3.py`; raw `mut/results.jsonl`, `round2.log`, `round3.log`, `lint.log`). `drop` removes the rows, `raise` states `write` for `write / 2`. A cell names a test whose
expectation is no longer met (a positive that stops verifying, or a twin that loses or gains a report). `none/n` = n tests tried, none noticed. `not run` = the time box.

Shapes: S static, M array member of a static `const` structure, L frozen local, ML member of a frozen structure; cell, row, scell (scalar leaf of a structure), nested, am (array member leaf); `--` = a row of no leaf.

## Settled by the targeted runs (round2.log, round3.log, lint.log)
| row | what fails without it |
|---|---|
| out-of-bounds rows of each index (S, L, M) | `bounds_static`, `bounds_local`, `bounds_member` (all 37 rows dropped: every expected `out-of-bounds` lost) |
| value AND flag share raised to `write`, holder requires (S cell, row, scell, am, nested) | `store_scalars`, `store_rows`, `store_struct` (scell and am), `store_member` |
| the same at `program_start` | **none in the tree: every mutant of a new draft VERIFIES** (`mut/drafts/const_arr_store_main_{cells,rows,struct,nested,array_member,member}.c`) |
| value share alone, or flag share alone, raised | lint only (a store asks both, so Silicon cannot see one) |
| liveness share raised, holder requires / `program_start` | `keep_live` (mutant verifies at requires) / lint |
| `fz_*` call with `N - 1` | `local_clause_{nested,rows,array_member}_store`, `member_local_clause_nested_store` (and any positive, by the exit share row) |
| the exit's share row dropped | lint only: no single mutant of a right program can fail it. With `N - 1` AND the row dropped, all four store twins VERIFY (the row is what stands there) |
| the `internal` rows before the freeze call | lint only (the call's precondition asks the same: a consequence) |
| own-amount terms `? (write / 2) : none` at a lend and in a loop snapshot | **none in the tree has such a term**; draft `const_arr_lend_member_beside.c` (verifies; with the 15 terms removed: `internal` at L26) |

## The matrix (one position and kind per line; only shapes that have the row are listed)

A `none` for `raise`, `exit-share`, `pre-call` or `bounds` is settled by the table above (the matrix tried positives first, at most 3 tests).
Open: the value rows marked `none` (`S-am`/`S-cell` `ps` `vlast`/`vlist`/`vzero`, `M-scell` `ps`/`req` `vzero`): no test tried claims that value; not settled.

| position | kind | edit | shape: test that fails |
|---|---|---|---|
| as-call | dperm | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| as-call | facts | drop | M--: not run; S--: not run |
| as-call | flag | drop | M-scell: not run; S-am: not run |
| as-call | live | drop | M--: not run; S--: not run |
| as-call | other | drop | M--: not run; M-scell: not run; S--: not run; S-am: not run |
| as-call | vperm | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| as-ret | dperm | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| as-ret | facts | drop | M--: not run; S--: not run |
| as-ret | flag | drop | L-cell: not run; M-?: not run; M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-scell: not run |
| as-ret | live | drop | M--: not run; S--: not run |
| as-ret | other | drop | L-cell: not run; M--: not run; M-?: not run; M-am: not run; M-cell: not run; M-scell: not run; S--: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| as-ret | vlist | drop | L-cell: not run; M-?: not run; M-am: not run; M-cell: not run; S-cell: not run |
| as-ret | vperm | drop | L-cell: not run; M-?: not run; M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| assert | bounds | drop | L--: none/3; M--: none/3; ML--: none/3; S--: none/3 |
| ens | dperm | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ens | dperm | raise | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ens | flag | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ens | live | drop | M--: not run; S--: not run |
| ens | live | raise | M--: not run; S--: not run |
| ens | other | drop | M-am: not run; M-cell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ens | vlast | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ens | vlist | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ens | vperm | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ens | vperm | raise | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ens | vzero | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| exit | exit-share | drop | L-am: none/3; L-cell: none/3; L-nested: none/2; L-row: none/3; L-scell: none/3; M-cell: none/3; M-scell: none/3; ML-nested: none/2; ML-scell: none/3; S-am: none/3; S-cell: none/3; S-row: none/2; S-scell: none/3 |
| freeze | fz-Nm1 | nm1 | L--: local_clause_rows_store; M--: member_param_store; ML--: member_local_clause_rows_store; S--: store_callee |
| freeze | fz-call | drop | L--: local_clause_rows; M--: member_param; ML--: member_local_clause_rows; S--: ptr_null_written_void |
| freeze | fz-ens-d | drop | L-am: local_clause_array_member; L-cell: local_before; L-nested: local_clause_nested; L-row: local_clause_rows; L-scell: local_before; M-cell: member_param; M-row: member_param; M-scell: member_param; ML-am: member_local_clause_array_member; ML-nested: member_local_clause_nested; ML-row: member_local_clause_rows; ML-scell: member_local_clause_nested; S-cell: ptr_null_written_void; S-row: row_param; S-scell: ptr_null_callback_written |
| freeze | fz-ens-v | drop | L-am: local_clause_array_member; L-cell: local_before; L-nested: local_clause_nested; L-row: local_clause_rows; L-scell: local_before; M-cell: member_param; M-row: member_param; M-scell: member_param; ML-am: member_local_clause_array_member; ML-nested: member_local_clause_nested; ML-row: member_local_clause_rows; ML-scell: member_local_clause_nested; S-cell: ptr_null_written_void; S-row: row_param; S-scell: ptr_null_callback_written |
| freeze | fz-old-d | drop | L-am: local_clause_array_member; L-cell: local_before; L-nested: local_clause_nested; L-row: local_clause_rows; L-scell: local_before; M-cell: member_param; M-row: member_param; M-scell: member_param; ML-am: member_local_clause_array_member; ML-nested: member_local_clause_nested; ML-row: member_local_clause_rows; ML-scell: member_local_clause_nested; S-cell: ptr_null_written_braces; S-row: row_param; S-scell: ptr_null_callback_written |
| freeze | fz-old-v | drop | L-am: local_clause_array_member; L-cell: local_before; L-nested: local_clause_nested; L-row: local_clause_rows; L-scell: local_before; M-cell: member_param; M-row: member_param; M-scell: member_param; ML-am: member_local_clause_array_member; ML-nested: member_local_clause_nested; ML-row: member_local_clause_rows; ML-scell: member_local_clause_nested; S-cell: ptr_null_written_braces; S-row: ptr_null_callback_written; S-scell: ptr_null_callback_written |
| freeze | fz-req-d | drop | L-am: local_clause_array_member; L-cell: local_before; L-nested: local_clause_nested; L-row: local_clause_rows; L-scell: local_before; M-cell: member_param; M-row: member_param; M-scell: member_param; ML-am: member_local_clause_array_member; ML-nested: member_local_clause_nested; ML-row: member_local_clause_rows; ML-scell: member_local_clause_nested; S-cell: ptr_null_written_void; S-row: row_param; S-scell: ptr_null_callback_written |
| freeze | fz-req-v | drop | L-am: local_clause_array_member; L-cell: local_before; L-nested: local_clause_nested; L-row: local_clause_rows; L-scell: local_before; M-cell: member_param; M-row: member_param; M-scell: member_param; ML-am: member_local_clause_array_member; ML-nested: member_local_clause_nested; ML-row: member_local_clause_rows; ML-scell: member_local_clause_nested; S-cell: ptr_null_written_void; S-row: row_param; S-scell: ptr_null_callback_written |
| freeze | pre-call | drop | L--: none/3; M--: none/3; ML--: none/3; S--: none/3 |
| inv | dperm | drop | M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-row: not run; S-scell: not run |
| inv | dperm | raise | M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-row: not run; S-scell: not run |
| inv | flag | drop | M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-row: not run; S-scell: not run |
| inv | live | drop | M--: not run; S--: not run |
| inv | live | raise | M--: not run; S--: not run |
| inv | vlast | drop | M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-row: not run; S-scell: not run |
| inv | vlist | drop | M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-row: not run; S-scell: not run |
| inv | vperm | drop | M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-row: not run; S-scell: not run |
| inv | vperm | raise | M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-row: not run; S-scell: not run |
| inv | vzero | drop | S-cell: not run; S-row: not run |
| inv-local | inv-share | drop | L-am: local_loop; L-scell: local_loop |
| ps | dperm | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ps | dperm | raise | M-am: none/3; M-cell: none/3; M-scell: none/3; S-am: none/3; S-cell: none/3; S-nested: none/3; S-row: none/3; S-scell: none/3 |
| ps | facts | drop | M--: not run; S--: not run |
| ps | facts-len | drop | S--: not run |
| ps | flag | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| ps | live | drop | M--: member_ptr; S--: struct_pointer |
| ps | live | raise | M--: none/3; S--: none/3 |
| ps | other | drop | S--: not run |
| ps | vlast | drop | M-am: member_rows; M-cell: member_ptr; M-scell: member_static_local; S-am: none/1; S-cell: none/1; S-nested: struct_nested; S-row: not run; S-scell: not run |
| ps | vlist | drop | M-am: member_rows; M-cell: member_ptr; M-scell: member_static_local; S-am: static_local; S-cell: none/1; S-nested: struct_nested; S-row: not run; S-scell: not run |
| ps | vperm | drop | M-am: member_rows; M-cell: member_ptr; M-scell: member_static_local; S-am: static_local; S-cell: static_local; S-nested: not run; S-row: not run; S-scell: not run |
| ps | vperm | raise | M-am: none/3; M-cell: none/3; M-scell: none/3; S-am: none/3; S-cell: none/3; S-nested: none/3; S-row: none/3; S-scell: none/3 |
| ps | vzero | drop | M-am: member_rows; M-cell: member_scalars; M-scell: none/1; S-am: cpp_spellings; S-cell: none/1; S-nested: not run; S-row: not run; S-scell: not run |
| req | dperm | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| req | dperm | raise | M-am: member_rows; M-cell: none/3; M-scell: member_static_local; S-am: none/3; S-cell: none/3; S-nested: none/3; S-row: none/3; S-scell: none/1 |
| req | facts | drop | M--: not run; S--: not run |
| req | facts-len | drop | S--: not run |
| req | flag | drop | M-am: not run; M-cell: not run; M-scell: not run; S-am: not run; S-cell: not run; S-nested: not run; S-row: not run; S-scell: not run |
| req | live | drop | M--: member_static_local; S--: rows_table |
| req | live | raise | M--: none/3; S--: none/3 |
| req | other | drop | S--: not run |
| req | vlast | drop | M-am: member_rows; M-cell: member_static_local; M-scell: member_static_local; S-am: static_local; S-cell: bool; S-nested: not run; S-row: not run; S-scell: not run |
| req | vlist | drop | M-am: member_rows; M-cell: member_static_local; M-scell: member_static_local; S-am: static_local; S-cell: bool; S-nested: not run; S-row: not run; S-scell: not run |
| req | vperm | drop | M-am: member_rows; M-cell: member_static_local; M-scell: member_static_local; S-am: static_local; S-cell: bool; S-nested: not run; S-row: not run; S-scell: not run |
| req | vperm | raise | M-am: member_rows; M-cell: none/3; M-scell: member_static_local; S-am: none/3; S-cell: none/3; S-nested: none/3; S-row: none/3; S-scell: none/1 |
| req | vzero | drop | M-am: member_rows; M-cell: member_scalars; M-scell: none/1; S-am: struct_member_arrays; S-cell: bool; S-nested: not run; S-row: not run; S-scell: not run |
| wf-assert | other | drop | M--: not run; S--: not run |
| wf-requires | facts | drop | M--: not run; S--: not run |
| wf-requires | facts-len | drop | S--: not run |
| wf-requires | other | drop | S--: not run |
