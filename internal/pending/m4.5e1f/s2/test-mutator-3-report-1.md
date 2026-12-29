# test-mutator-3 report 1 (M4.5e1f session 2, Part P's tests; 2026-12-29 04:41Z to 05:15Z)

## Result
- 52 new files under tests/memory (git add -N): 16 positives (14 shapes + the 2 approved flips), 36 must-fail. 1 existing file changed: tests/memory/main_args_callee_keeps.c (its `Pins:` comment named the file to be deleted; no `expect:` line, no code).
- To delete at the commit (orchestrator): tests/memory/negative/range_loop_after_keep_pin.c, tests/memory/negative/main_args_callee_consumes.c.
- Final binary S/frozen/p3: run_tests.py on the then 54, 180 passed, 0 failed (run tag p3a); of the 52 kept files that is 172 passed (not rerun after the two deletions below; regenerating changes no file). The two-range pin changed after that and was rerun on p3 (2 passed, tag tworanges).
- --check-headers: 16494 of 16494 ok, 0 orphan goldens.
- Silicon set: heldgroup_loop_consume L26, main_args_loop_literal_callee_consumes L29, heap_array_loop_share_given_false_alarm L24: at their expect lines on base and on p3, both modes. The two old pin files at their expect lines on base (L23, L25); their code is verified on p3 under the new names.
- Positives on base: 15 give `permission` at the loop (both modes); range_loop_least_return.c verifies (the regression test).
- Smoke sweep (S/tools/probe.py): 100 probes over the 16 positives and the 2 older changed programs (8 more were the deleted element test's, also reported), both modes (their Viper differs beyond comments): all reported, longest 6 s, no statement without a marked row.
- Each of the 6 pins with its keeping call removed verifies on p3, both modes (the pins' programs are correct).
- Times on p3: positives 4.1 to 10.2 s (base 4.4 to 9.2 s). Longest run of the set: range_loop_least_two_ranges_pin.c c++20 29.4 s (no least statement in it: the base's text).

## Cut (from 71 drafts)
- vacuity and vacuity_body twins of for, global, lend, string, element, return (FORMS = while, offset, struct, rows, matrix, guarded, parts, heap, nested keep both).
- 12 `_gone` twins over an owned range; one kept, moved from `while` to `for` (range_loop_least_for_gone.c). heap_gone stays.
- pins two_cells (clause (b) again) and struct_cell (clauses (b) and (d); struct_three pins (d)).
## Added against the cut
- 4 twins, because --check-headers requires every positive under tests/memory/ to be the `twin:` of an error test: vacuity of string, global, return (element's went with its positive); vacuity_body of lend (the call's statement inside a loop body).
- New pins: cell (clause (b)), const_table (a), heap_range (c). Kept: two_ranges (b, the second, a very ordinary shape), struct_three (d), keep_in_body (question 1911).

## Deleted at the orchestrator's word (05:12Z)
- tests/memory/range_loop_least_element.c and negative/range_loop_least_element_vacuity.c (the Viper lint, the base's too, refuses that loop's older conjuncts; copies in internal/pending/m4.5e1f/s2/programs/, identical to the deleted files). Item 6's element-atom shape has no test now.

## Corrections after a first run
- range_loop_least_parts_ensures.c: one `expect:` line became two (two `permission` errors on the `return` line, `*s` and `s->a`).
- Witness locals `a`, `w`, `v` marked [[maybe_unused]] (C++ front-end warning #550 failed the run; native -Werror failed on `a` too). Lines moved with them.
- range_loop_least_two_ranges_pin.c: `m > 2` to `m >= n`, the `i < m` guard dropped (107.9 s to 29.4 s).

## Not run
scripts/test_run_tests.py (harness unchanged; no count pin of it counts these files: count_error_twins reads tests/scalar only), check.sh, viper_mutate.py, lint. No counsel call.

## Index operations
`git add -N` on new files; `git rm --cached` on my own intent-to-add drafts that were cut (never tracked in HEAD; the two element files with --force, as allowed). One `rm` with shell variables in its target was refused by the harness's safety check (nothing ran); rerun with the two literal paths, as its message suggests.

## Generators
S/test-mutator-3/gen_tests.py then gen_extra.py. gen_extra.py reads the two old pin files: after their deletion it cannot be rerun.

## Table
| test (tests/memory/) | p3: answer, s c23 / c++20 | base: answer, s c23 / c++20 |
|---|---|---|
| main_args_callee_consumes.c | verified, 6.0 / 5.7 | permission L26, 5.0 / 4.7 |
| neg/heap_array_loop_share_given_false_alarm.c | permission L24, 3.5 / 3.6 | permission L24, 6.7 / 5.2 |
| neg/heldgroup_loop_consume.c | permission L26, 3.8 / 3.6 | permission L26, 5.1 / 7.9 |
| neg/main_args_callee_consumes_end.c | check L31, 6.0 / 5.8 | - |
| neg/main_args_callee_keeps_end.c | check L32, 5.8 / 5.7 | - |
| neg/main_args_loop_literal_callee_consumes.c | permission L29, 3.6 / 3.6 | permission L29, 7.4 / 5.1 |
| neg/range_loop_after_keep_vacuity.c | check L29, 5.8 / 5.5 | - |
| neg/rll_cell_pin.c | permission L23, 5.8 / 5.8 | - |
| neg/rll_const_table_pin.c | permission L25, 5.9 / 5.7 | - |
| neg/rll_for_gone.c | permission L41, 5.2 / 5.0 | - |
| neg/rll_global_vacuity.c | check L33, 6.0 / 5.4 | - |
| neg/rll_guarded_vacuity.c | check L31, 6.1 / 5.6 | - |
| neg/rll_guarded_vacuity_body.c | check L28, 5.6 / 5.1 | - |
| neg/rll_heap_gone.c | permission L52, 5.8 / 5.7 | - |
| neg/rll_heap_range_pin.c | permission L34, 6.2 / 6.1 | - |
| neg/rll_heap_vacuity.c | check L40, 6.8 / 7.1 | - |
| neg/rll_heap_vacuity_body.c | check L37, 6.7 / 7.0 | - |
| neg/rll_keep_in_body_pin.c | permission L28, 5.4 / 5.6 | - |
| neg/rll_lend_vacuity_body.c | check L35, 5.9 / 6.1 | - |
| neg/rll_matrix_vacuity.c | check L31, 7.5 / 7.6 | - |
| neg/rll_matrix_vacuity_body.c | check L28, 6.9 / 6.6 | - |
| neg/rll_nested_vacuity.c | check L34, 7.5 / 6.5 | - |
| neg/rll_nested_vacuity_body.c | check L28, 6.9 / 6.2 | - |
| neg/rll_offset_vacuity.c | check L29, 5.3 / 5.4 | - |
| neg/rll_offset_vacuity_body.c | check L26, 5.0 / 5.5 | - |
| neg/rll_parts_ensures.c | permission L36 permission L36, 8.7 / 7.6 | - |
| neg/rll_parts_vacuity.c | check L36, 8.8 / 8.1 | - |
| neg/rll_parts_vacuity_body.c | check L33, 9.7 / 8.9 | - |
| neg/rll_return_vacuity.c | check L30, 5.9 / 5.6 | - |
| neg/rll_rows_vacuity.c | check L31, 6.1 / 6.3 | - |
| neg/rll_rows_vacuity_body.c | check L28, 5.8 / 5.9 | - |
| neg/rll_string_vacuity.c | check L27, 6.7 / 7.3 | - |
| neg/rll_struct_ensures.c | permission L35, 18.7 / 9.2 | - |
| neg/rll_struct_three_pin.c | permission L29, 6.7 / 6.1 | - |
| neg/rll_struct_vacuity.c | check L36, 14.1 / 10.4 | - |
| neg/rll_struct_vacuity_body.c | check L33, 11.6 / 8.5 | - |
| neg/rll_two_ranges_pin.c | permission L23, 7.1 / 29.4 | - |
| neg/rll_while_ensures.c | permission L30, 5.9 / 6.0 | - |
| neg/rll_while_vacuity.c | check L31, 6.2 / 6.0 | - |
| neg/rll_while_vacuity_body.c | check L28, 7.0 / 5.2 | - |
| range_loop_after_keep.c | verified, 7.0 / 5.2 | permission L24, 4.6 / 4.4 |
| rll_for.c | verified, 7.2 / 5.8 | permission L24, 4.7 / 4.5 |
| rll_global.c | verified, 6.6 / 5.8 | permission L26, 4.7 / 4.5 |
| rll_guarded.c | verified, 6.4 / 5.7 | permission L24, 4.8 / 4.6 |
| rll_heap.c | verified, 6.4 / 6.6 | permission L35, 5.3 / 5.3 |
| rll_lend.c | verified, 5.7 / 5.9 | permission L32, 4.9 / 4.8 |
| rll_matrix.c | verified, 7.6 / 7.7 | permission L24, 5.1 / 5.0 |
| rll_nested.c | verified, 8.2 / 6.7 | permission L24, 4.7 / 4.7 |
| rll_offset.c | verified, 6.3 / 5.5 | permission L24, 4.7 / 4.7 |
| rll_parts.c | verified, 9.0 / 8.9 | permission L29, 4.8 / 4.9 |
| rll_return.c | verified, 6.5 / 7.5 | verified, 5.7 / 9.2 |
| rll_rows.c | verified, 7.9 / 6.2 | permission L24, 4.8 / 5.7 |
| rll_string.c | verified, 6.1 / 4.8 | permission L23, 4.5 / 7.6 |
| rll_struct.c | verified, 10.2 / 6.2 | permission L29, 4.9 / 7.0 |
| rll_while.c | verified, 5.2 / 4.1 | permission L24, 4.5 / 5.7 |
| neg/range_loop_after_keep_pin.c (to delete) | not run | permission L23, 5.7 / 4.4 |
| neg/main_args_callee_consumes.c (to delete) | not run | permission L25, 5.9 / 4.8 |

## Files (git status --porcelain tests)
 A tests/memory/main_args_callee_consumes.c
 M tests/memory/main_args_callee_keeps.c
 A tests/memory/negative/main_args_callee_consumes_end.c
 A tests/memory/negative/main_args_callee_keeps_end.c
 A tests/memory/negative/range_loop_after_keep_vacuity.c
 A tests/memory/negative/range_loop_least_cell_pin.c
 A tests/memory/negative/range_loop_least_const_table_pin.c
 A tests/memory/negative/range_loop_least_for_gone.c
 A tests/memory/negative/range_loop_least_global_vacuity.c
 A tests/memory/negative/range_loop_least_guarded_vacuity.c
 A tests/memory/negative/range_loop_least_guarded_vacuity_body.c
 A tests/memory/negative/range_loop_least_heap_gone.c
 A tests/memory/negative/range_loop_least_heap_range_pin.c
 A tests/memory/negative/range_loop_least_heap_vacuity.c
 A tests/memory/negative/range_loop_least_heap_vacuity_body.c
 A tests/memory/negative/range_loop_least_keep_in_body_pin.c
 A tests/memory/negative/range_loop_least_lend_vacuity_body.c
 A tests/memory/negative/range_loop_least_matrix_vacuity.c
 A tests/memory/negative/range_loop_least_matrix_vacuity_body.c
 A tests/memory/negative/range_loop_least_nested_vacuity.c
 A tests/memory/negative/range_loop_least_nested_vacuity_body.c
 A tests/memory/negative/range_loop_least_offset_vacuity.c
 A tests/memory/negative/range_loop_least_offset_vacuity_body.c
 A tests/memory/negative/range_loop_least_parts_ensures.c
 A tests/memory/negative/range_loop_least_parts_vacuity.c
 A tests/memory/negative/range_loop_least_parts_vacuity_body.c
 A tests/memory/negative/range_loop_least_return_vacuity.c
 A tests/memory/negative/range_loop_least_rows_vacuity.c
 A tests/memory/negative/range_loop_least_rows_vacuity_body.c
 A tests/memory/negative/range_loop_least_string_vacuity.c
 A tests/memory/negative/range_loop_least_struct_ensures.c
 A tests/memory/negative/range_loop_least_struct_three_pin.c
 A tests/memory/negative/range_loop_least_struct_vacuity.c
 A tests/memory/negative/range_loop_least_struct_vacuity_body.c
 A tests/memory/negative/range_loop_least_two_ranges_pin.c
 A tests/memory/negative/range_loop_least_while_ensures.c
 A tests/memory/negative/range_loop_least_while_vacuity.c
 A tests/memory/negative/range_loop_least_while_vacuity_body.c
 A tests/memory/range_loop_after_keep.c
 A tests/memory/range_loop_least_for.c
 A tests/memory/range_loop_least_global.c
 A tests/memory/range_loop_least_guarded.c
 A tests/memory/range_loop_least_heap.c
 A tests/memory/range_loop_least_lend.c
 A tests/memory/range_loop_least_matrix.c
 A tests/memory/range_loop_least_nested.c
 A tests/memory/range_loop_least_offset.c
 A tests/memory/range_loop_least_parts.c
 A tests/memory/range_loop_least_return.c
 A tests/memory/range_loop_least_rows.c
 A tests/memory/range_loop_least_string.c
 A tests/memory/range_loop_least_struct.c
 A tests/memory/range_loop_least_while.c
