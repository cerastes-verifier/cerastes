# T-R: rules A to C, prototype r2 (frozen/r2) against the base (frozen/base); C23 and C++20; lane clang4, 8 jobs

Outcome `category Lnn` is the error(s) of `cerastes verify` (first three); times in seconds of the lane run. Programs: `t-r/`, `t-r/g/`, `t-r/times/`. No run exited 3.


## 1 pins of rules A to C

| program | mode | base | s | r2 | s | change |
|---|---|---|---|---|---|---|
| pin_matrix_depth3_loop_reach_false_alarm | c++20 | check L27 | 10 | verified | 10 | now verified |
| pin_matrix_depth3_loop_reach_false_alarm | c23 | check L27 | 11 | verified | 10 | now verified |
| pin_range_struct_loop_keep_false_alarm | c++20 | postcondition L25 | 8 | verified | 8 | now verified |
| pin_range_struct_loop_keep_false_alarm | c23 | postcondition L25 | 8 | verified | 8 | now verified |
| pin_struct_array_loop_cell_store_false_alarm | c++20 | check L24 | 7 | verified | 7 | now verified |
| pin_struct_array_loop_cell_store_false_alarm | c23 | check L24 | 8 | verified | 7 | now verified |
| pin_struct_array_loop_store_false_alarm | c++20 | check L25 | 10 | verified | 11 | now verified |
| pin_struct_array_loop_store_false_alarm | c23 | check L25 | 12 | verified | 11 | now verified |

## 2a right column

| program | mode | base | s | r2 | s | change |
|---|---|---|---|---|---|---|
| R_array_members_elem | c++20 | postcondition L16 | 49 | verified | 18 | now verified |
| R_array_members_elem | c23 | postcondition L16 | 40 | verified | 18 | now verified |
| R_arrow_array_vs_scalar | c++20 | postcondition L15 | 8 | verified | 7 | now verified |
| R_arrow_array_vs_scalar | c23 | postcondition L15 | 8 | verified | 7 | now verified |
| R_arrow_scalar_vs_array | c++20 | postcondition L15 | 8 | verified | 7 | now verified |
| R_arrow_scalar_vs_array | c23 | postcondition L15 | 9 | verified | 7 | now verified |
| R_call_member_of_local | c++20 | check L20 | 9 | verified | 8 | now verified |
| R_call_member_of_local | c23 | check L20 | 11 | verified | 8 | now verified |
| R_call_range_local | c++20 | check L20 | 8 | verified | 9 | now verified |
| R_call_range_local | c23 | check L20 | 8 | verified | 9 | now verified |
| R_call_struct | c++20 | check L21 | 7 | verified | 7 | now verified |
| R_call_struct | c23 | check L21 | 9 | verified | 7 | now verified |
| R_depth2_inner_member | c++20 | postcondition L16 | 6 | verified | 7 | now verified |
| R_depth2_inner_member | c23 | postcondition L16 | 7 | verified | 7 | now verified |
| R_global_array_elem | c++20 | check L15 | 7 | verified | 7 | now verified |
| R_global_array_elem | c23 | check L15 | 7 | verified | 7 | now verified |
| R_global_main_parts | c++20 | verified | 6 | verified | 7 |  |
| R_global_main_parts | c23 | verified | 6 | verified | 7 |  |
| R_matrix_member_first | c++20 | check L15 | 7 | verified | 7 | now verified |
| R_matrix_member_first | c23 | check L15 | 7 | verified | 7 | now verified |
| R_matrix_vs_scalar_member | c++20 | check L15 | 7 | verified | 7 | now verified |
| R_matrix_vs_scalar_member | c23 | check L15 | 8 | verified | 7 | now verified |
| R_static_elem_only | c++20 | check L18 | 11 | verified | 11 | now verified |
| R_static_elem_only | c23 | check L18 | 11 | verified | 11 | now verified |
| R_static_local | c++20 | check L17 | 11 | check L17 | 11 |  |
| R_static_local | c23 | check L17 | 14 | check L17 | 12 |  |
| R_two_inner_members | c++20 | postcondition L16 | 8 | verified | 7 | now verified |
| R_two_inner_members | c23 | postcondition L16 | 8 | verified | 7 | now verified |
| R_two_local_structs | c++20 | check L15 | 7 | verified | 6 | now verified |
| R_two_local_structs | c23 | check L15 | 10 | verified | 6 | now verified |

## 2b wrong column (spared place really written)

| program | mode | base | s | r2 | s | change |
|---|---|---|---|---|---|---|
| W_alias_member | c++20 | check L16 | 6 | check L16 | 7 |  |
| W_alias_member | c23 | check L16 | 6 | check L16 | 7 |  |
| W_break_iteration | c++20 | check L18 | 7 | check L18 | 7 |  |
| W_break_iteration | c23 | check L18 | 7 | check L18 | 7 |  |
| W_call_c | c++20 | check L20 | 8 | check L20 | 7 |  |
| W_call_c | c23 | check L20 | 7 | check L20 | 7 |  |
| W_callee_loaded_ptr | c++20 | permission L19, permission L21, permission L21 | 17 | permission L19, permission L21, permission L21 | 16 |  |
| W_callee_loaded_ptr | c23 | permission L19, permission L21, permission L21 | 18 | permission L19, permission L21, permission L21 | 17 |  |
| W_callee_takes_struct | c++20 | check L21 | 8 | check L21 | 8 |  |
| W_callee_takes_struct | c23 | check L21 | 8 | check L21 | 8 |  |
| W_coldread_global | c++20 | check L17 | 5 | check L17 | 6 |  |
| W_coldread_global | c23 | check L17 | 5 | check L17 | 6 |  |
| W_coldread_param | c++20 | check L16 | 6 | check L16 | 6 |  |
| W_coldread_param | c23 | check L16 | 6 | check L16 | 6 |  |
| W_deref_copy | c++20 | check L17 | 13 | check L17 | 12 |  |
| W_deref_copy | c23 | check L17 | 14 | check L17 | 13 |  |
| W_global_alias | c++20 | check L17 | 6 | check L17 | 6 |  |
| W_global_alias | c23 | check L17 | 7 | check L17 | 7 |  |
| W_global_elem_same | c++20 | check L15 | 6 | check L15 | 7 |  |
| W_global_elem_same | c23 | check L15 | 7 | check L15 | 7 |  |
| W_nested_loop | c++20 | check L21 | 7 | check L21 | 8 |  |
| W_nested_loop | c23 | check L21 | 8 | check L21 | 8 |  |
| W_param_b_same_member | c++20 | check L15 | 11 | check L15 | 13 |  |
| W_param_b_same_member | c23 | check L15 | 12 | check L15 | 13 |  |
| W_ptr_same_array | c++20 | check L16 | 7 | check L16 | 7 |  |
| W_ptr_same_array | c23 | check L16 | 7 | check L16 | 7 |  |
| W_range_callee_elem | c++20 | check L22 | 9 | check L22 | 11 |  |
| W_range_callee_elem | c23 | check L22 | 8 | check L22 | 10 |  |
| W_range_param | c++20 | check L16 | 8 | check L16 | 9 |  |
| W_range_param | c23 | check L16 | 9 | check L16 | 9 |  |
| W_same_member_elem | c++20 | check L14 | 7 | check L14 | 9 |  |
| W_same_member_elem | c23 | check L14 | 7 | check L14 | 8 |  |
| W_struct_copy | c++20 | check L15 | 12 | check L15 | 15 |  |
| W_struct_copy | c23 | check L15 | 14 | check L15 | 16 |  |
| W_two_ptr_same_member | c++20 | check L15 | 6 | check L15 | 8 |  |
| W_two_ptr_same_member | c23 | check L15 | 6 | check L15 | 8 |  |

## 3 global arrays held by name (r2 gap fix)

| program | mode | base | s | r2 | s | change |
|---|---|---|---|---|---|---|
| g/G_elem_store_loses_local | c++20 | check L16 | 9 | check L16 | 9 |  |
| g/G_elem_store_loses_local | c23 | check L16 | 10 | check L16 | 9 |  |
| g/G_matrix_local_write | c++20 | postcondition L17 | 8 | verified | 8 | now verified |
| g/G_matrix_local_write | c23 | postcondition L17 | 8 | verified | 8 | now verified |
| g/G_scalar_arr_local_write | c++20 | postcondition L17 | 7 | verified | 7 | now verified |
| g/G_scalar_arr_local_write | c23 | postcondition L17 | 7 | verified | 7 | now verified |
| g/G_scalar_reads_local_write | c++20 | verified | 7 | verified | 7 |  |
| g/G_scalar_reads_local_write | c23 | verified | 7 | verified | 7 |  |
| g/G_struct_arr_local_write | c++20 | postcondition L17 | 10 | verified | 9 | now verified |
| g/G_struct_arr_local_write | c23 | postcondition L17 | 10 | verified | 9 | now verified |
| g/W_matrix_by_name | c++20 | check L16 | 7 | check L16 | 7 |  |
| g/W_matrix_by_name | c23 | check L16 | 7 | check L16 | 7 |  |
| g/W_scalar_arr_by_name | c++20 | check L16 | 7 | check L16 | 6 |  |
| g/W_scalar_arr_by_name | c23 | check L16 | 7 | check L16 | 6 |  |
| g/W_scalar_arr_callee | c++20 | check L21 | 6 | check L21 | 6 |  |
| g/W_scalar_arr_callee | c23 | check L21 | 7 | check L21 | 7 |  |
| g/W_scalar_arr_pointer | c++20 | check L16 | 6 | check L16 | 6 |  |
| g/W_scalar_arr_pointer | c23 | check L16 | 6 | check L16 | 7 |  |
| g/W_struct_arr_by_name | c++20 | check L16 | 7 | check L16 | 7 |  |
| g/W_struct_arr_by_name | c23 | check L16 | 8 | check L16 | 8 |  |

## 4 reads shares on a global beside a pointer that may be it

| program | mode | base | s | r2 | s | change |
|---|---|---|---|---|---|---|
| g/M_reads_global_and_ptr | c++20 | verified | 11 | verified | 11 |  |
| g/M_reads_global_and_ptr | c23 | verified | 12 | verified | 12 |  |
| g/M_reads_global_and_ptr_claim | c++20 | postcondition L15 | 11 | postcondition L15 | 11 |  |
| g/M_reads_global_and_ptr_claim | c23 | postcondition L15 | 11 | postcondition L15 | 11 |  |
| g/M_reads_global_local_store | c++20 | postcondition L17 | 8 | postcondition L17 | 9 |  |
| g/M_reads_global_local_store | c23 | postcondition L17 | 9 | postcondition L17 | 9 |  |
| g/M_reads_global_member_alias_body | c++20 | check L17 | 9 | check L17 | 8 |  |
| g/M_reads_global_member_alias_body | c23 | check L17 | 9 | check L17 | 9 |  |
| g/M_reads_global_member_ptr_is_member | c++20 | refused (front end) | 0 | refused (front end) | 0 |  |
| g/M_reads_global_member_ptr_is_member | c23 | refused (front end) | 0 | refused (front end) | 0 |  |
| g/M_reads_global_member_store | c++20 | postcondition L16 | 12 | postcondition L16 | 11 |  |
| g/M_reads_global_member_store | c23 | postcondition L16 | 12 | postcondition L16 | 12 |  |

## 5 right programs that must not end in exit 3

| program | mode | base | s | r2 | s | change |
|---|---|---|---|---|---|---|
| X_addr_taken_callee | c++20 | check L21 | 7 | verified | 9 | now verified |
| X_addr_taken_callee | c23 | check L21 | 8 | verified | 9 | now verified |
| X_coldread_global | c++20 | verified | 5 | verified | 6 |  |
| X_coldread_global | c23 | verified | 5 | verified | 6 |  |
| X_coldread_local | c++20 | check L21 | 5 | verified | 6 | now verified |
| X_coldread_local | c23 | check L21 | 6 | verified | 6 | now verified |
| X_coldread_param | c++20 | verified | 6 | verified | 6 |  |
| X_coldread_param | c23 | verified | 6 | verified | 6 |  |
| X_goto_return | c++20 | check L20, check L22 | 8 | verified | 9 | now verified |
| X_goto_return | c23 | check L20, check L22 | 7 | verified | 9 | now verified |
| X_inner_ptr | c++20 | verified | 6 | verified | 7 |  |
| X_inner_ptr | c23 | verified | 7 | verified | 7 |  |
| X_p_eq_q_spared | c++20 | postcondition L15 | 6 | verified | 7 | now verified |
| X_p_eq_q_spared | c23 | postcondition L15 | 6 | verified | 7 | now verified |
| X_range_global | c++20 | verified | 6 | verified | 8 |  |
| X_range_global | c23 | verified | 6 | verified | 8 |  |
| X_range_param | c++20 | verified | 10 | verified | 11 |  |
| X_range_param | c23 | verified | 10 | verified | 11 |  |
| X_two_ptr_same_member | c++20 | postcondition L15 | 8 | verified | 7 | now verified |
| X_two_ptr_same_member | c23 | postcondition L15 | 7 | verified | 8 | now verified |

## 6 loop tests of the corpus (times)

| program | mode | base | s | r2 | s | change |
|---|---|---|---|---|---|---|
| times/const_mem_arr_loop_store | c++20 | permission L20 | 7 | permission L20 | 8 |  |
| times/const_mem_arr_loop_store | c23 | permission L20 | 8 | permission L20 | 8 |  |
| times/forall_struct_loop_fill | c++20 | verified | 10 | verified | 11 |  |
| times/forall_struct_loop_fill | c23 | verified | 10 | verified | 12 |  |
| times/global_pointer_loop_keeps | c++20 | permission L25, permission L25 | 6 | permission L25, permission L25 | 6 |  |
| times/global_pointer_loop_keeps | c23 | permission L25, permission L25 | 6 | permission L25, permission L25 | 7 |  |
| times/matrix_depth3_loop_reach | c++20 | verified | 9 | verified | 9 |  |
| times/matrix_depth3_loop_reach | c23 | verified | 9 | verified | 10 |  |
| times/matrix_loop_reach | c++20 | verified | 11 | verified | 11 |  |
| times/matrix_loop_reach | c23 | verified | 12 | verified | 12 |  |
| times/range_struct_loop | c++20 | verified | 10 | verified | 10 |  |
| times/range_struct_loop | c23 | verified | 9 | verified | 10 |  |
| times/range_struct_loop_reach | c++20 | invariant-preserved L39 | 10 | invariant-preserved L39 | 10 |  |
| times/range_struct_loop_reach | c23 | invariant-preserved L39 | 10 | invariant-preserved L39 | 10 |  |
| times/struct_array_loops | c++20 | verified | 7 | verified | 8 |  |
| times/struct_array_loops | c23 | verified | 8 | verified | 9 |  |
| times/struct_chain_loop_keeps | c++20 | permission L27, permission L27 | 8 | permission L27, permission L27 | 8 |  |
| times/struct_chain_loop_keeps | c23 | permission L27, permission L27 | 8 | permission L27, permission L27 | 9 |  |
| times/struct_leaf_loop_keeps | c++20 | permission L24 | 6 | permission L24 | 6 |  |
| times/struct_leaf_loop_keeps | c23 | permission L24 | 6 | permission L24 | 6 |  |
