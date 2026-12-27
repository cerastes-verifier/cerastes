# Table T-F, Parts A and Z (test-mutator-b, 2026-12-27)

[R] Each pin copied unchanged to `S/test-mutator-b/tf/pins/`, run with `cerastes verify` (memrun, Silicon included) in the modes of its header, on the frozen base (`S/frozen/base`, fceea164a0) and on my copy of the first Part A build (15:11:36Z, `S/test-mutator-b/build/`; frozen locals not built in it). Outputs `S/test-mutator-b/tf/out/`, runner `tf/run.py`, raw `tf/results.log`.
Flip drafts: `S/test-mutator-b/flips/` (made by `flips/make.py`; tests/ not touched). Measured with the harness on the 15:52Z build copy (`build3/`, il-analyst-l's lower.cpp of 15:35:59Z): 119 results, 0 failed (verify in every mode plus native-ok gcc and clang for the 19 positives); `harness-flips.log`.

| Pin (tests/memory/negative/) | Listed (1532, 1535) | Base | First build | Changed file (flips/tests/) | Changed file, 15:52Z build |
|---|---|---|---|---|---|
| `const_array_reject_bool.c` | verified | rejected unsupported_type L9 | exit 2 'nothing to verify' | `memory/const_arr_bool_reader.c` | verified (all modes) |
| `const_array_reject_enum.c` | verified | rejected unsupported_type L10 | exit 2 'nothing to verify' | `memory/const_arr_enum_reader.c` | verified (all modes) |
| `const_array_reject_typedef.c` | verified | rejected unsupported_declaration L10; rejected unsupported_type L11 | exit 2 'nothing to verify' | `memory/const_arr_typedef_reader.c` | verified (all modes) |
| `const_array_reject_struct_elem.c` | verified | rejected unsupported_type L12 | exit 2 'nothing to verify' | `memory/const_arr_struct_reader.c` | verified (all modes) |
| `const_array_reject_matrix.c` | verified | rejected unsupported_type L9 | exit 2 'nothing to verify' | `memory/const_arr_matrix_reader.c` | verified (all modes) |
| `const_array_reject_no_initializer.c` | verified | rejected unsupported_declaration L10 | exit 2 'nothing to verify' | `memory/const_arr_zero_reader.c` | verified (all modes) |
| `fnptr_const_tab_reject_struct.c` | verified | rejected unsupported_type L28; rejected unsupported_expression L32 | verified | `memory/const_arr_struct_fnptr_table.c` | verified (all modes) |
| `const_obj_reject_matrix_local.c` | verified | rejected unsupported_type L11 | exit 3 internal (frozen locals not built) | `memory/const_arr_local_matrix.c` | verified (all modes) |
| `const_obj_reject_struct_bool_array.c` | verified | rejected unsupported_declaration L15; rejected unsupported_declaration L19 | verified | `memory/const_arr_member_local_bool.c` | verified (all modes) |
| `const_obj_reject_struct_enum_array.c` | verified | rejected unsupported_declaration L16 | verified | `memory/const_arr_member_local_enum.c` | verified (all modes) |
| `const_obj_reject_struct_pointer_array.c` | verified | rejected unsupported_declaration L15 | verified | `memory/const_arr_member_local_pointer.c` | verified (all modes) |
| `const_obj_reject_struct_rows.c` | verified | rejected unsupported_declaration L16 | exit 3 internal (frozen locals not built) | `memory/const_arr_member_local_rows.c` | verified (all modes) |
| `const_obj_reject_struct_array_of_structs.c` | verified | rejected unsupported_declaration L21 | exit 3 internal (frozen locals not built) | `memory/const_arr_member_local_structs.c` | verified (all modes) |
| `const_stat_struct_reject_bool_array.c` | verified | rejected unsupported_declaration L13 | verified | `memory/const_arr_member_stat_bool.c` | verified (all modes) |
| `const_stat_struct_reject_enum_array.c` | verified | rejected unsupported_declaration L15 | verified | `memory/const_arr_member_stat_enum.c` | verified (all modes) |
| `const_stat_struct_reject_matrix.c` | verified | rejected unsupported_declaration L13 | verified | `memory/const_arr_member_stat_matrix.c` | verified (all modes) |
| `const_stat_struct_reject_pointer_array.c` | verified | rejected unsupported_declaration L15 | verified | `memory/const_arr_member_stat_pointer.c` | verified (all modes) |
| `const_stat_struct_reject_struct_array.c` | verified | rejected unsupported_declaration L18 | verified | `memory/const_arr_member_stat_structs.c` | verified (all modes) |
| `scalar/negative/reject_sizeof_string.c` | verified | rejected unsupported_type L9 | verified | `scalar/sizeof_string_return.c` | verified (all modes) |
| `array_rows_reject_const.c` | lifetime + null-dereference at L14, L19, L24 | rejected unsupported_type L12; rejected unsupported_type L17; rejected unsupported_type L22 | error lifetime L14; error null-dereference L14; error lifetime L19; error null-dereference L19; error lifetime L24; error null-dereference L24 | same name; 6 expect lines | lifetime + null-dereference at its L16, L21, L26 (the same three statements) |
| `fnptr_const_tab_reject_matrix.c` | out-of-bounds @ L26 | rejected unsupported_type L22 | error out-of-bounds L26 | same name | out-of-bounds @ L26 |
| `const_array_reject_pointer_elem.c` | stays | rejected unsupported_type L9 | rejected unsupported_type L9 | unchanged | - |
| `struct_array_reject_members.c` | stays | rejected unsupported_declaration L26; rejected unsupported_declaration L31; rejected unsupported_annotation L46; rejected unsupported_annotation L51; rejected unsupported_declaration L56 | rejected unsupported_declaration L26; rejected unsupported_declaration L31; rejected unsupported_annotation L46; rejected unsupported_annotation L51; rejected unsupported_declaration L56 | unchanged | - |
| `const_stat_struct_reject_header_bool.c` | stays | rejected unsupported_annotation L13 | rejected unsupported_annotation L13 | unchanged | - |

**The rest of the corpus** [R, edg-backend report 3, not rerun by me, on frozen/s3d (15:11Z, frozen locals not built)]: base Viper 35818 of 35818 files identical; 6720 refusal runs, only these 21 files change their texts. To repeat on the final tree.
**`// twin:` lines:** no file in tests/ or doc/ names any of the 21 (grep), so nothing is re-pointed. The positives drop their own `// twin:` and `// Pre-registered` lines, as session 2's flips did; the `// <- here` comments go with them.
**Line numbers of `array_rows_reject_const.c`:** the program is byte for byte; six expect lines in place of three and one second comment line dropped move the code down by two (14, 19, 24 become 16, 21, 26).
