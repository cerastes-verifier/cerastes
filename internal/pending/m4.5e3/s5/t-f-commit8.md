# T-F for Commit 8 (questions 416, 1966): raw refusal texts that change; tag, line and outcome do not

Covered by question 1966 and V-0's "but for the texts T-F lists" (the coordinator, 2026-12-28): no word of the owner needed unless a tag, a line or an outcome changes.
Source: `stale_texts.py rows` over m3-v0/rej-out, S15's session-start base and A's runs.  Searched again on the joined tree (edg-backend-3, 2026-12-28 23:3xZ): `rows S/asm/rej-out` (19 runs) and Commit 8's raw refusals against Commit 7's (S/c8/verdict.txt): 7,276 runs, 19 texts in 12 files changed, exit, tag and line the same everywhere.

Corpus (tests/memory/negative/, both modes):
| file | lines | text |
|---|---|---|
| ptr_spec_reject_quantifier_bases.c | 124 | pointer argument of a quantifier in code |
| array_rows_param_depth3_reject_struct_elements.c | 26 27 34 35 | element of an array of structures whose declaration is not accepted |
| array_rows_struct_elem_nested_reject_positions.c | 56 63 71 79 85 151 | same |
| const_arr_ptr_null_callback.cpp | 41 46 | same |
| const_arr_ptr_null_library_leaf.cpp | 30 | same |
| const_arr_ptr_pick_callback.cpp | 33 | same |
| const_arr_ptr_pick_places.cpp | 50 | same |
| const_arr_reject_element_leaves.c | 71 | same |
| const_arr_reject_local_matrix_member.c | 30 36 42 48 54 | same |
| const_arr_reject_local_shapes.cpp | 36 42 | same |
| const_mem_reject_array_global.c | 19 | same (S15's, found on the joined tree) |
| const_mem_reject_array_local.c | 18 | same (S15's) |

Self-test: `e1e2e_rej_rowparam_of_a_pure_function` (selftest_cases37.inc 916), expected string "Part F" -> "M8" (on the plan's text-only list; stale_texts.py changes it).
