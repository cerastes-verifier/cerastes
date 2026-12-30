# Lane F stage 1: Silicon flags (question 1707 (a)); limit 300 s

**Answer of stage 1 (complete, 2026-12-30: 150 rows, three settings; the box at load 30 to 140; the close cases measured again on the workstation).**
1. **`--moreJoins=2` is out:** it ends verified, correct programs with status 3 (`c1_reads4`, `c2_params_drop`, `c2_params_quiet`, `call_struct2_cell_R`), and reports that are right today with status 3 too.
2. **`--exhaleMode=2` for every unit** (today only for a unit with a predicate): no false alarm goes; no verdict changes but one. **It removes one time-out:** `l1.c` in C23 (a structure and arrays with `const` in a loop) has no verdict in 900 s today, and a verdict in 140 s and 278 s
   with the flag (C++20: 173 s today, 209 s with it). `j06t.c` 113 s and 176 s today, 79 s and 75 s with it. Elsewhere within the noise. *Against it:* two pinned false alarms (`heap_loop_replace`, `heap_loop_swap`) gain one more wrong `invalid-free` row.
3. **By the plan's letter stage 2 is due** (a time-out removed): the tests stage of the whole suite under `--exhaleMode=2`, every outcome compared. NOT run: it needs the box's uncapped hours (21:00 to 05:00 UTC), which the mutation run has. Then the owner's word, with both tables.
4. C1, C2 and F6 themselves gain nothing from either flag: C1 verifies with four `reads` in 123 s, five and six have no verdict in 300 s; C2's four shapes verify in 11 s to 64 s; F6 stays a false alarm.
Cells: exit status, `category@line` of each error, wall time. `NOT MEASURED` is a kill by a limit.

| set | program | mode | today | --exhaleMode=2 | --moreJoins=2 |
|---|---|---|---|---|---|
| fa | array_loop_fill_then_read_false_alarm | c++20 | 1 uninitialized@19 (6 s) | 1 uninitialized@19 (6 s) | 1 uninitialized@19 (6 s) |
| fa | array_loop_fill_then_read_false_alarm | c23 | 1 uninitialized@19 (6 s) | 1 uninitialized@19 (6 s) | 1 uninitialized@19 (6 s) |
| fa | array_loop_self_write_false_alarm | c++20 | 1 postcondition@23 (13 s) | 1 postcondition@23 (13 s) | 3 array_loop_self_write_false_alarm.c:14: internal check: an a (8 s) |
| fa | array_loop_self_write_false_alarm | c23 | 1 postcondition@23 (14 s) | 1 postcondition@23 (13 s) | 3 array_loop_self_write_false_alarm.c:16: internal check: an a (7 s) |
| fa | array_rows_struct_elem_member_atom_wf_tie_false_alarm | c++20 | 1 division-by-zero@20 (7 s) | 1 division-by-zero@20 (7 s) | 1 division-by-zero@20 (7 s) |
| fa | array_rows_struct_elem_member_atom_wf_tie_false_alarm | c23 | 1 division-by-zero@20 (8 s) | 1 division-by-zero@20 (8 s) | 1 division-by-zero@20 (8 s) |
| fa | array_struct_loop_keep_false_alarm | c++20 | 1 check@24 (9 s) | 1 check@24 (9 s) | 1 check@24 (8 s) |
| fa | array_struct_loop_keep_false_alarm | c23 | 1 check@24 (9 s) | 1 check@24 (9 s) | 1 check@24 (9 s) |
| fa | fnptr_tab_whole_two_lends_false_alarm | c++20 | 1 check@34 (6 s) | 1 check@34 (6 s) | 1 check@34 (6 s) |
| fa | fnptr_tab_whole_two_lends_false_alarm | c23 | 1 check@34 (6 s) | 1 check@34 (6 s) | 1 check@34 (6 s) |
| fa | forall_one_term_false_alarm | c++20 | 1 postcondition@25 (8 s) | 1 postcondition@25 (8 s) | 1 postcondition@25 (7 s) |
| fa | forall_one_term_false_alarm | c23 | 1 postcondition@25 (9 s) | 1 postcondition@25 (8 s) | 1 postcondition@25 (7 s) |
| fa | forall_struct_check_guard_false_alarm | c++20 | 1 uninitialized@26 (7 s) | 1 uninitialized@26 (7 s) | 1 uninitialized@26 (8 s) |
| fa | forall_struct_check_guard_false_alarm | c23 | 1 uninitialized@26 (8 s) | 1 uninitialized@26 (8 s) | 1 uninitialized@26 (7 s) |
| fa | forall_struct_loop_member_false_alarm | c++20 | 1 permission@31 (11 s) | 1 permission@31 (10 s) | 1 permission@31 (10 s) |
| fa | forall_struct_loop_member_false_alarm | c23 | 1 permission@31 (12 s) | 1 permission@31 (12 s) | 1 permission@31 (13 s) |
| fa | forall_struct_post_read_false_alarm | c++20 | 1 division-by-zero@21 (7 s) | 1 division-by-zero@21 (7 s) | 1 division-by-zero@21 (6 s) |
| fa | forall_struct_post_read_false_alarm | c23 | 1 division-by-zero@21 (6 s) | 1 division-by-zero@21 (7 s) | 1 division-by-zero@21 (7 s) |
| fa | heap_array_loop_share_given_false_alarm | c++20 | 1 permission@24 (8 s) | 1 permission@24 (8 s) | 1 permission@24 (8 s) |
| fa | heap_array_loop_share_given_false_alarm | c23 | 1 permission@24 (7 s) | 1 permission@24 (7 s) | 1 permission@24 (7 s) |
| fa | heap_loop_replace_false_alarm | c++20 | 1 invalid-free@36 leak@39 permission@39 permission@39 permission@39 permission@39 invalid-free@41 invalid-free@41 leak@43 (17 s) | 1 invalid-free@36 invalid-free@36 leak@39 permission@39 permission@39 permission@39 permission@39 invalid-free@41 invalid-free@41 leak@43 (18 s) | 1 invalid-free@36 leak@39 invalid-free@41 invalid-free@41 leak@43 (16 s) |
| fa | heap_loop_replace_false_alarm | c23 | 1 invalid-free@36 leak@39 permission@39 permission@39 permission@39 permission@39 invalid-free@41 invalid-free@41 leak@43 (18 s) | 1 invalid-free@36 invalid-free@36 leak@39 permission@39 permission@39 permission@39 permission@39 invalid-free@41 invalid-free@41 leak@43 (18 s) | 1 invalid-free@36 leak@39 invalid-free@41 invalid-free@41 leak@43 (16 s) |
| fa | heap_loop_swap_false_alarm | c++20 | 1 lifetime@33 lifetime@34 invalid-free@38 invalid-free@39 invalid-free@39 leak@41 (13 s) | 1 lifetime@33 lifetime@34 invalid-free@38 invalid-free@38 invalid-free@39 invalid-free@39 leak@41 (14 s) | 1 lifetime@33 lifetime@34 invalid-free@38 invalid-free@39 leak@41 (9 s) |
| fa | heap_loop_swap_false_alarm | c23 | 1 lifetime@33 lifetime@34 invalid-free@38 invalid-free@39 invalid-free@39 leak@41 (15 s) | 1 lifetime@33 lifetime@34 invalid-free@38 invalid-free@38 invalid-free@39 invalid-free@39 leak@41 (16 s) | 1 lifetime@33 lifetime@34 invalid-free@38 invalid-free@39 leak@41 (9 s) |
| fa | loop_written_moved_owns_false_alarm | c++20 | 1 permission@27 permission@27 permission@28 (10 s) | 1 permission@27 permission@27 permission@28 (10 s) | 3 loop_written_moved_owns_false_alarm.c:19: internal check: an (6 s) |
| fa | loop_written_moved_owns_false_alarm | c23 | 1 permission@27 permission@27 permission@28 (10 s) | 1 permission@27 permission@27 permission@28 (10 s) | 3 loop_written_moved_owns_false_alarm.c:21: internal check: an (6 s) |
| fa | marked_pointee_loop_call_false_alarm | c++20 | 1 leak@31 permission@31 invalid-free@32 leak@33 (15 s) | 1 leak@31 permission@31 invalid-free@32 leak@33 (16 s) | 1 leak@31 permission@31 invalid-free@32 leak@33 (11 s) |
| fa | marked_pointee_loop_call_false_alarm | c23 | 1 leak@31 permission@31 invalid-free@32 leak@33 (16 s) | 1 leak@31 permission@31 invalid-free@32 leak@33 (15 s) | 1 leak@31 permission@31 invalid-free@32 leak@33 (11 s) |
| fa | matrix_depth3_loop_reach_false_alarm | c++20 | 1 check@27 (10 s) | 1 check@27 (10 s) | 1 check@27 (9 s) |
| fa | matrix_depth3_loop_reach_false_alarm | c23 | 1 check@27 (11 s) | 1 check@27 (11 s) | 1 check@27 (11 s) |
| fa | old_loop_entry_cell_atom_false_alarm | c++20 | 1 permission@17 (7 s) | 1 permission@17 (7 s) | 1 permission@17 (6 s) |
| fa | old_loop_entry_cell_atom_false_alarm | c23 | 1 permission@17 (7 s) | 1 permission@17 (7 s) | 1 permission@17 (7 s) |
| fa | old_loop_entry_loaded_place_false_alarm | c++20 | 1 permission@18 (9 s) | 1 permission@18 (8 s) | 1 permission@18 (8 s) |
| fa | old_loop_entry_loaded_place_false_alarm | c23 | 1 permission@18 (9 s) | 1 permission@18 (9 s) | 1 permission@18 (9 s) |
| fa | owning_field_loop_chain_cell_write_false_alarm | c++20 | 1 invalid-free@48 invalid-free@48 invalid-free@48 leak@55 permission@55 permission@55 invalid-free@56 invalid-free@56 invalid-free@56 invalid-free@57 (69 s) | 1 invalid-free@48 invalid-free@48 invalid-free@48 leak@55 permission@55 permission@55 invalid-free@56 invalid-free@56 invalid-free@56 invalid-free@57 (68 s) | 3 Silicon reported if.failed at line 487 of the program, which invalid-free@48 invalid-free@48 invalid-free@48 permission@55 invalid-free@56 invalid-free@56 invalid-free@56 invalid-free@57 (19 s) |
| fa | owning_field_loop_chain_cell_write_false_alarm | c23 | 1 invalid-free@48 invalid-free@48 invalid-free@48 leak@55 permission@55 permission@55 invalid-free@56 invalid-free@56 invalid-free@56 invalid-free@57 (68 s) | 1 invalid-free@48 invalid-free@48 invalid-free@48 leak@55 permission@55 permission@55 invalid-free@56 invalid-free@56 invalid-free@56 invalid-free@57 (68 s) | 3 Silicon reported if.failed at line 487 of the program, which invalid-free@48 invalid-free@48 invalid-free@48 permission@55 invalid-free@56 invalid-free@56 invalid-free@56 invalid-free@57 (19 s) |
| fa | owning_field_loop_chain_null_owner_false_alarm | c++20 | 1 invalid-free@35 invalid-free@35 invalid-free@35 invalid-free@36 (22 s) | 1 invalid-free@35 invalid-free@35 invalid-free@35 invalid-free@36 (22 s) | 3 Silicon reported assignment.failed at line 368 of the progra invalid-free@35 invalid-free@35 invalid-free@35 invalid-free@36 (11 s) |
| fa | owning_field_loop_chain_null_owner_false_alarm | c23 | 1 invalid-free@35 invalid-free@35 invalid-free@35 invalid-free@36 (23 s) | 1 invalid-free@35 invalid-free@35 invalid-free@35 invalid-free@36 (23 s) | 3 Silicon reported assignment.failed at line 368 of the progra invalid-free@35 invalid-free@35 invalid-free@35 invalid-free@36 (11 s) |
| fa | owning_field_loop_main_alias_false_alarm | c++20 | 1 permission@39 permission@39 permission@41 invalid-free@42 (16 s) | 1 permission@39 permission@39 permission@41 invalid-free@42 (16 s) | 1 permission@39 permission@39 permission@41 invalid-free@42 (9 s) |
| fa | owning_field_loop_main_alias_false_alarm | c23 | 1 permission@39 permission@39 permission@41 invalid-free@42 (16 s) | 1 permission@39 permission@39 permission@41 invalid-free@42 (16 s) | 1 permission@39 permission@39 permission@41 invalid-free@42 (9 s) |
| fa | owning_field_loop_owner_replaced_alias_false_alarm | c++20 | 1 invalid-free@30 invalid-free@30 invalid-free@30 lifetime@32 uninitialized@40 (16 s) | 1 invalid-free@30 invalid-free@30 invalid-free@30 lifetime@32 uninitialized@40 (16 s) | 1 invalid-free@30 invalid-free@30 invalid-free@30 lifetime@32 uninitialized@40 (13 s) |
| fa | owning_field_loop_owner_replaced_alias_false_alarm | c23 | 1 invalid-free@30 invalid-free@30 invalid-free@30 lifetime@32 uninitialized@40 (16 s) | 1 invalid-free@30 invalid-free@30 invalid-free@30 lifetime@32 uninitialized@40 (16 s) | 1 invalid-free@30 invalid-free@30 invalid-free@30 lifetime@32 uninitialized@40 (13 s) |
| fa | owning_field_loop_struct_copy_int_false_alarm | c++20 | 1 uninitialized@34 (15 s) | 1 uninitialized@34 (15 s) | 1 lifetime@34 uninitialized@34 (11 s) |
| fa | owning_field_loop_struct_copy_int_false_alarm | c23 | 1 uninitialized@34 (14 s) | 1 uninitialized@34 (15 s) | 1 lifetime@34 uninitialized@34 (10 s) |
| fa | owning_global_leaf_replace_member_false_alarm | c++20 | 1 invalid-free@45 invalid-free@45 invalid-free@45 uninitialized@45 lifetime@51 permission@57 permission@57 permission@57 permission@57 leak@58 permission@58 permission@58 uninitialized@58 uninitialized@58 (227 s) | 1 invalid-free@45 invalid-free@45 invalid-free@45 uninitialized@45 lifetime@51 permission@57 permission@57 permission@57 permission@57 leak@58 permission@58 permission@58 uninitialized@58 uninitialized@58 (250 s) | 3 Silicon reported assignment.failed at line 490 of the progra invalid-free@45 uninitialized@45 permission@50 leak@58 permission@58 uninitialized@58 uninitialized@58 (113 s) |
| fa | owning_global_leaf_replace_member_false_alarm | c23 | 1 invalid-free@45 invalid-free@45 invalid-free@45 uninitialized@45 lifetime@51 permission@57 permission@57 permission@57 permission@57 leak@58 permission@58 permission@58 uninitialized@58 uninitialized@58 (228 s) | 1 invalid-free@45 invalid-free@45 invalid-free@45 uninitialized@45 lifetime@51 permission@57 permission@57 permission@57 permission@57 leak@58 permission@58 permission@58 uninitialized@58 uninitialized@58 (250 s) | 3 Silicon reported assignment.failed at line 490 of the progra invalid-free@45 uninitialized@45 permission@50 leak@58 permission@58 uninitialized@58 uninitialized@58 (112 s) |
| fa | owning_global_leaf_replace_struct_false_alarm | c++20 | 3 timeout (301 s) | 3 timeout (301 s) | 3 Silicon reported assignment.failed at line 548 of the progra invalid-free@47 uninitialized@47 permission@52 leak@60 lifetime@60 leak@63 permission@63 uninitialized@63 uninitialized@63 (116 s) |
| fa | owning_global_leaf_replace_struct_false_alarm | c23 | 3 timeout (301 s) | 3 timeout (301 s) | 3 Silicon reported assignment.failed at line 548 of the progra invalid-free@47 uninitialized@47 permission@52 leak@60 lifetime@60 leak@63 permission@63 uninitialized@63 uninitialized@63 (118 s) |
| fa | owning_global_loop_replace_call_type_false_alarm | c++20 | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 permission@42 lifetime@43 permission@44 (11 s) | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 permission@42 lifetime@43 permission@44 (12 s) | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 permission@42 lifetime@43 permission@44 (11 s) |
| fa | owning_global_loop_replace_call_type_false_alarm | c23 | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 permission@42 lifetime@43 permission@44 (11 s) | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 permission@42 lifetime@43 permission@44 (11 s) | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 permission@42 lifetime@43 permission@44 (11 s) |
| fa | owning_global_loop_replace_expr_false_alarm | c++20 | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 uninitialized@50 (14 s) | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 uninitialized@50 (14 s) | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 uninitialized@50 (11 s) |
| fa | owning_global_loop_replace_expr_false_alarm | c23 | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 uninitialized@50 (13 s) | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 uninitialized@50 (14 s) | 1 invalid-free@37 invalid-free@37 invalid-free@37 lifetime@39 uninitialized@50 (12 s) |
| fa | owning_global_loop_replace_name_false_alarm | c++20 | 1 invalid-free@31 invalid-free@31 invalid-free@31 lifetime@33 uninitialized@41 (14 s) | 1 invalid-free@31 invalid-free@31 invalid-free@31 lifetime@33 uninitialized@41 (14 s) | 1 invalid-free@31 invalid-free@31 invalid-free@31 lifetime@33 uninitialized@41 (11 s) |
| fa | owning_global_loop_replace_name_false_alarm | c23 | 1 invalid-free@31 invalid-free@31 invalid-free@31 lifetime@33 uninitialized@41 (14 s) | 1 invalid-free@31 invalid-free@31 invalid-free@31 lifetime@33 uninitialized@41 (14 s) | 1 invalid-free@31 invalid-free@31 invalid-free@31 lifetime@33 uninitialized@41 (11 s) |
| fa | owning_global_loop_replace_ptrptr_false_alarm | c++20 | 1 invalid-free@32 invalid-free@32 invalid-free@32 lifetime@34 permission@42 (16 s) | 1 invalid-free@32 invalid-free@32 invalid-free@32 lifetime@34 permission@42 (16 s) | 1 invalid-free@32 invalid-free@32 invalid-free@32 lifetime@34 permission@42 (12 s) |
| fa | owning_global_loop_replace_ptrptr_false_alarm | c23 | 1 invalid-free@32 invalid-free@32 invalid-free@32 lifetime@34 permission@42 (16 s) | 1 invalid-free@32 invalid-free@32 invalid-free@32 lifetime@34 permission@42 (15 s) | 1 invalid-free@32 invalid-free@32 invalid-free@32 lifetime@34 permission@42 (12 s) |
| fa | pred_addr_getter_check_guard_false_alarm | c++20 | 1 lifetime@82 (9 s) | 1 lifetime@82 (9 s) | 1 invalid-free@52 lifetime@82 (8 s) |
| fa | pred_addr_getter_check_guard_false_alarm | c23 | 1 lifetime@82 (9 s) | 1 lifetime@82 (8 s) | 1 invalid-free@52 lifetime@82 (8 s) |
| fa | pred_get_false_alarm_before_instance_ensures | c++20 | 1 permission@26 (5 s) | 1 permission@26 (5 s) | 1 permission@26 (5 s) |
| fa | pred_get_false_alarm_before_instance_ensures | c23 | 1 permission@26 (5 s) | 1 permission@26 (5 s) | 1 permission@26 (5 s) |
| fa | pred_get_false_alarm_before_instance_requires | c++20 | 1 permission@25 (5 s) | 1 permission@25 (5 s) | 1 permission@25 (5 s) |
| fa | pred_get_false_alarm_before_instance_requires | c23 | 1 permission@25 (5 s) | 1 permission@25 (5 s) | 1 permission@25 (5 s) |
| fa | pred_get_false_alarm_guarded_application | c++20 | 1 permission@31 (6 s) | 1 permission@31 (6 s) | 1 permission@31 (6 s) |
| fa | pred_get_false_alarm_guarded_application | c23 | 1 permission@31 (6 s) | 1 permission@31 (5 s) | 1 permission@31 (5 s) |
| fa | range_struct_loop_keep_false_alarm | c++20 | 1 postcondition@25 (10 s) | 1 postcondition@25 (8 s) | 1 postcondition@25 (8 s) |
| fa | range_struct_loop_keep_false_alarm | c23 | 1 postcondition@25 (10 s) | 1 postcondition@25 (10 s) | 1 postcondition@25 (8 s) |
| fa | struct_array_loop_cell_store_false_alarm | c++20 | 1 check@24 (8 s) | 1 check@24 (8 s) | 1 check@24 (7 s) |
| fa | struct_array_loop_cell_store_false_alarm | c23 | 1 check@24 (9 s) | 1 check@24 (7 s) | 1 check@24 (8 s) |
| fa | struct_array_loop_malloc_fill_false_alarm | c++20 | 1 uninitialized@29 (8 s) | 1 uninitialized@29 (8 s) | 1 uninitialized@29 (8 s) |
| fa | struct_array_loop_malloc_fill_false_alarm | c23 | 1 uninitialized@29 (7 s) | 1 uninitialized@29 (8 s) | 1 uninitialized@29 (8 s) |
| fa | struct_array_loop_owner_member_reassign_false_alarm | c++20 | 1 invalid-free@36 invalid-free@36 leak@39 permission@39 permission@40 leak@41 (54 s) | 1 invalid-free@36 invalid-free@36 leak@39 permission@39 permission@40 leak@41 (54 s) | 3 Silicon's output is not a banner and one verdict (unexpected invalid-free@36 invalid-free@36 permission@39 permission@40 leak@41 (21 s) |
| fa | struct_array_loop_owner_member_reassign_false_alarm | c23 | 1 invalid-free@36 invalid-free@36 leak@39 permission@39 permission@40 leak@41 (54 s) | 1 invalid-free@36 invalid-free@36 leak@39 permission@39 permission@40 leak@41 (54 s) | 3 Silicon's output is not a banner and one verdict (unexpected invalid-free@36 invalid-free@36 permission@39 permission@40 leak@41 (22 s) |
| fa | struct_array_loop_partnerless_false_alarm | c++20 | 1 permission@26 (6 s) | 1 permission@26 (6 s) | 1 permission@26 (6 s) |
| fa | struct_array_loop_partnerless_false_alarm | c23 | 1 permission@26 (6 s) | 1 permission@26 (6 s) | 1 permission@26 (6 s) |
| fa | struct_array_loop_store_false_alarm | c++20 | 1 check@25 (11 s) | 1 check@25 (11 s) | 1 check@25 (13 s) |
| fa | struct_array_loop_store_false_alarm | c23 | 1 check@25 (12 s) | 1 check@25 (12 s) | 1 check@25 (13 s) |
| fa | struct_array_reads_tie_false_alarm | c++20 | 1 overflow@14 (6 s) | 1 overflow@14 (6 s) | 1 overflow@14 (7 s) |
| fa | struct_array_reads_tie_false_alarm | c23 | 1 overflow@14 (6 s) | 1 overflow@14 (6 s) | 1 overflow@14 (7 s) |
| fa | struct_array_static_cover_false_alarm | c++20 | 1 permission@18 (6 s) | 1 permission@18 (6 s) | 1 permission@18 (6 s) |
| fa | struct_array_static_cover_false_alarm | c23 | 1 permission@18 (6 s) | 1 permission@18 (6 s) | 1 permission@18 (6 s) |
| fa | struct_member_array_struct_wf_tie_false_alarm | c++20 | 1 division-by-zero@20 (7 s) | 1 division-by-zero@20 (7 s) | 1 division-by-zero@20 (8 s) |
| fa | struct_member_array_struct_wf_tie_false_alarm | c23 | 1 division-by-zero@20 (7 s) | 1 division-by-zero@20 (7 s) | 1 division-by-zero@20 (8 s) |
| fa23 | array_address_null_test_false_alarm | c23 | 2  (0 s) | 2  (0 s) | 2  (0 s) |
| fa23 | vlibc_alloc_loop_replace_false_alarm | c23 | 1 invalid-free@37 invalid-free@37 invalid-free@37 leak@40 permission@40 permission@40 invalid-free@42 invalid-free@42 leak@44 (26 s) | 1 invalid-free@37 invalid-free@37 invalid-free@37 leak@40 permission@40 permission@40 invalid-free@42 invalid-free@42 leak@44 (26 s) | 1 invalid-free@37 leak@40 invalid-free@42 invalid-free@42 leak@44 (16 s) |
| c1 | c1_reads4 | c++20 | 0 verified (123 s) | 0 verified (140 s) | 3 c1_reads4.c:17: internal check: Silicon's own check of the p (17 s) |
| c1 | c1_reads4 | c23 | 0 verified (124 s) | 0 verified (139 s) | 3 c1_reads4.c:17: internal check: Silicon's own check of the p (16 s) |
| c1 | c1_reads4_loop | c++20 | 3 timeout (300 s) | 3 timeout (301 s) | 3 c1_reads4_loop.c:10: internal check: an automatic permission (70 s) |
| c1 | c1_reads4_loop | c23 | 3 timeout (300 s) | 3 timeout (301 s) | 3 c1_reads4_loop.c:12: internal check: an automatic permission (62 s) |
| c1 | c1_reads5 | c++20 | 3 timeout (301 s) | 3 timeout (301 s) | 3 c1_reads5.c:17: internal check: Silicon's own check of the p (36 s) |
| c1 | c1_reads5 | c23 | 3 timeout (301 s) | 3 timeout (301 s) | 3 c1_reads5.c:17: internal check: Silicon's own check of the p (47 s) |
| c1 | c1_reads6 | c++20 | 3 timeout (301 s) | 3 timeout (301 s) | 3 c1_reads6.c:17: internal check: Silicon's own check of the p (62 s) |
| c1 | c1_reads6 | c23 | 3 timeout (301 s) | 3 timeout (301 s) | 3 c1_reads6.c:17: internal check: Silicon's own check of the p (62 s) |
| c1 | c1_reads6_wrong | c++20 | 3 timeout (301 s) | 3 timeout (301 s) | 3 c1_reads6_wrong.c:17: internal check: Silicon's own check of (118 s) |
| c1 | c1_reads6_wrong | c23 | 3 timeout (301 s) | 3 timeout (301 s) | 3 c1_reads6_wrong.c:17: internal check: Silicon's own check of (275 s) |
| c1c2 | c2_members_drop | c++20 | 0 verified (40 s) | 0 verified (33 s) | 0 verified (11 s) |
| c1c2 | c2_members_drop | c23 | 0 verified (64 s) | 0 verified (43 s) | 0 verified (12 s) |
| c1c2 | c2_members_drop_wrong | c++20 | 1 permission@20 (18 s) | 1 permission@20 (11 s) | 1 permission@20 (10 s) |
| c1c2 | c2_members_drop_wrong | c23 | 1 permission@20 (20 s) | 1 permission@20 (11 s) | 1 permission@20 (9 s) |
| c1c2 | c2_members_quiet | c++20 | 0 verified (11 s) | 0 verified (11 s) | 0 verified (11 s) |
| c1c2 | c2_members_quiet | c23 | 0 verified (12 s) | 0 verified (12 s) | 0 verified (11 s) |
| c1c2 | c2_params_drop | c++20 | 0 verified (51 s) | 0 verified (54 s) | 3 c2_params_drop.c:10: internal check: an automatic permission (8 s) |
| c1c2 | c2_params_drop | c23 | 0 verified (59 s) | 0 verified (57 s) | 3 c2_params_drop.c:12: internal check: an automatic permission (10 s) |
| c1c2 | c2_params_quiet | c++20 | 0 verified (43 s) | 0 verified (34 s) | 3 c2_params_quiet.c:10: internal check: an automatic permissio (8 s) |
| c1c2 | c2_params_quiet | c23 | 0 verified (15 s) | 0 verified (22 s) | 3 c2_params_quiet.c:12: internal check: an automatic permissio (8 s) |
| c4 | four_outputs_no_verdict | c++20 | 3 timeout (301 s) | 3 timeout (301 s) | 3 four_outputs_no_verdict.c:47: internal check: Silicon's own  (44 s) |
| c4 | four_outputs_no_verdict | c23 | 3 timeout (300 s) | 3 timeout (301 s) | 3 four_outputs_no_verdict.c:47: internal check: Silicon's own  (19 s) |
| c4 | i01_owning_both_correct | c++20 | 3 timeout (302 s) | 3 timeout (302 s) | 1 permission@11 permission@17 permission@19 permission@19 permission@19 (161 s) |
| c4 | i01_owning_both_correct | c23 | 3 timeout (301 s) | 3 timeout (302 s) | 3 timeout (303 s) |
| cost | c12t | c++20 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | c12t | c23 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | call_struct2_cell_R | c++20 | 0 verified (110 s) | 0 verified (81 s) | 3 call_struct2_cell_R.c:29: internal check: Silicon's own chec (8 s) |
| cost | call_struct2_cell_R | c23 | 0 verified (131 s) | 0 verified (82 s) | 3 call_struct2_cell_R.c:29: internal check: Silicon's own chec (11 s) |
| cost | call_struct2_cell_Wa | c++20 | 3 timeout (300 s) | 3 timeout (300 s) | 3 call_struct2_cell_Wa.c:29: internal check: Silicon's own che (8 s) |
| cost | call_struct2_cell_Wa | c23 | 3 timeout (300 s) | 3 timeout (300 s) | 3 call_struct2_cell_Wa.c:29: internal check: Silicon's own che (8 s) |
| cost | call_struct3_keep_R | c++20 | 0 verified (24 s) | 0 verified (29 s) | 0 verified (25 s) |
| cost | call_struct3_keep_R | c23 | 0 verified (22 s) | 0 verified (26 s) | 0 verified (29 s) |
| cost | call_struct3_keep_Wa | c++20 | 1 check@34 (34 s) | 1 check@34 (37 s) | 1 check@34 (202 s) |
| cost | call_struct3_keep_Wa | c23 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | d6s | c++20 | 3 timeout (301 s) | 3 timeout (301 s) | 3 d6s.c:15: internal check: Silicon's own check of the precond permission@15 (10 s) |
| cost | d6s | c23 | 3 timeout (300 s) | 3 timeout (301 s) | 3 d6s.c:15: internal check: Silicon's own check of the precond permission@15 (11 s) |
| cost | j06t | c++20 | 1 precondition@21 (236 s) | 1 precondition@21 (91 s) | 3 j06t.c:20: internal check: Silicon's own check of the precon (8 s) |
| cost | j06t | c23 | 1 precondition@21 (239 s) | 1 precondition@21 (91 s) | 3 j06t.c:20: internal check: Silicon's own check of the precon (8 s) |
| cost | l1 | c++20 | 1 overflow@17 postcondition@20 (173 s) | 1 overflow@17 postcondition@20 (209 s) | 1 overflow@17 postcondition@20 (135 s) |
| cost | l1 | c23 | 3 timeout (300 s) | 1 overflow@17 postcondition@20 (274 s) | 1 overflow@17 postcondition@20 (136 s) |
| cost | pf5 | c++20 | 3 timeout (301 s) | 3 timeout (301 s) | 3 timeout (300 s) |
| cost | pf5 | c23 | 3 timeout (301 s) | 3 timeout (301 s) | 3 timeout (300 s) |
| cost | s1h | c++20 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | s1h | c23 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | w4_pass | c++20 | 0 verified (18 s) | 0 verified (16 s) | 0 verified (16 s) |
| cost | w4_pass | c23 | 0 verified (16 s) | 0 verified (15 s) | 0 verified (17 s) |
| cost | w4_unwritten | c++20 | 1 uninitialized@22 (34 s) | 1 uninitialized@22 (33 s) | 1 uninitialized@22 (33 s) |
| cost | w4_unwritten | c23 | 1 uninitialized@22 (59 s) | 1 uninitialized@22 (56 s) | 1 uninitialized@22 (52 s) |
| cost | w4_writes_only | c++20 | 0 verified (12 s) | 0 verified (11 s) | 0 verified (12 s) |
| cost | w4_writes_only | c23 | 0 verified (11 s) | 0 verified (11 s) | 0 verified (11 s) |
| cost | w4_wrong | c++20 | 1 check@23 (47 s) | 1 check@23 (44 s) | 1 check@23 (44 s) |
| cost | w4_wrong | c23 | 1 check@23 (115 s) | 1 check@23 (107 s) | 1 check@23 (116 s) |
| cost | w8_nocheck | c++20 | 0 verified (278 s) | 0 verified (281 s) | 0 verified (235 s) |
| cost | w8_nocheck | c23 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | w8_pass | c++20 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | w8_pass | c23 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | w8_pure_only | c++20 | 0 verified (4 s) | 0 verified (4 s) | 0 verified (4 s) |
| cost | w8_pure_only | c23 | 0 verified (4 s) | 0 verified (4 s) | 0 verified (4 s) |
| cost | w8_unwritten | c++20 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | w8_unwritten | c23 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | w8_writes_only | c++20 | 0 verified (250 s) | 0 verified (254 s) | 0 verified (239 s) |
| cost | w8_writes_only | c23 | 3 timeout (300 s) | 3 timeout (300 s) | 0 verified (296 s) |
| cost | w8_wrong | c++20 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | w8_wrong | c23 | 3 timeout (300 s) | 3 timeout (300 s) | 3 timeout (300 s) |
| cost | z01_two_members | c++20 | 3 timeout (300 s) | 3 timeout (301 s) | 3 timeout (301 s) |
| cost | z01_two_members | c23 | 3 timeout (301 s) | 3 timeout (301 s) | 3 timeout (301 s) |

## Rows whose exit status or error lines differ between settings (50)

### fa/array_loop_self_write_false_alarm.c++20
- today: exit 1, 13 s
    - `array_loop_self_write_false_alarm.c:23: error: postcondition: the postcondition of `f` may not hold`
- eh2: exit 1, 13 s
    - `array_loop_self_write_false_alarm.c:23: error: postcondition: the postcondition of `f` may not hold`
- mj2: exit 3, 8 s
    - `cerastes: error: array_loop_self_write_false_alarm.c:14: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant acc(lvloc(block_of(v_a__2)).lv, kl_v_a__2__0) might not hold on entry. There might be insufficient permission to access lvloc(block_of(v_a__2)).lv (program.vpr@104.15--104.60))`

### fa/array_loop_self_write_false_alarm.c23
- today: exit 1, 14 s
    - `array_loop_self_write_false_alarm.c:23: error: postcondition: the postcondition of `f` may not hold`
- eh2: exit 1, 13 s
    - `array_loop_self_write_false_alarm.c:23: error: postcondition: the postcondition of `f` may not hold`
- mj2: exit 3, 7 s
    - `cerastes: error: array_loop_self_write_false_alarm.c:16: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant acc(lvloc(block_of(v_a__2)).lv, kl_v_a__2__0) might not hold on entry. There might be insufficient permission to access lvloc(block_of(v_a__2)).lv (program.vpr@104.15--104.60))`

### fa/heap_loop_replace_false_alarm.c++20
- today: exit 1, 17 s
    - `heap_loop_replace_false_alarm.c:36: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends with `*p` holding something other than what it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends with `*q` holding something other than what it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `*p` that it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `*q` that it began with`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_replace_false_alarm.c:43: error: leak: `mixed` may return while it still owns an allocation that its `ensures` does not hand back`
- eh2: exit 1, 18 s
    - `heap_loop_replace_false_alarm.c:36: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:36: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_replace_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends with `*p` holding something other than what it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends with `*q` holding something other than what it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `*p` that it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `*q` that it began with`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_replace_false_alarm.c:43: error: leak: `mixed` may return while it still owns an allocation that its `ensures` does not hand back`
- mj2: exit 1, 16 s
    - `heap_loop_replace_false_alarm.c:36: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_replace_false_alarm.c:43: error: leak: `mixed` may return while it still owns an allocation that its `ensures` does not hand back`

### fa/heap_loop_replace_false_alarm.c23
- today: exit 1, 18 s
    - `heap_loop_replace_false_alarm.c:36: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends with `*p` holding something other than what it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends with `*q` holding something other than what it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `*p` that it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `*q` that it began with`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_replace_false_alarm.c:43: error: leak: `mixed` may return while it still owns an allocation that its `ensures` does not hand back`
- eh2: exit 1, 18 s
    - `heap_loop_replace_false_alarm.c:36: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:36: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_replace_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends with `*p` holding something other than what it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends with `*q` holding something other than what it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `*p` that it began with`
    - `heap_loop_replace_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `*q` that it began with`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_replace_false_alarm.c:43: error: leak: `mixed` may return while it still owns an allocation that its `ensures` does not hand back`
- mj2: exit 1, 16 s
    - `heap_loop_replace_false_alarm.c:36: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_replace_false_alarm.c:41: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_replace_false_alarm.c:43: error: leak: `mixed` may return while it still owns an allocation that its `ensures` does not hand back`

### fa/heap_loop_swap_false_alarm.c++20
- today: exit 1, 13 s
    - `heap_loop_swap_false_alarm.c:33: error: lifetime: uses `p` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:34: error: lifetime: uses `q` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:38: error: invalid-free: frees `p`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_swap_false_alarm.c:41: error: leak: `swapper` may return while it still owns an allocation that its `ensures` does not hand back`
- eh2: exit 1, 14 s
    - `heap_loop_swap_false_alarm.c:33: error: lifetime: uses `p` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:34: error: lifetime: uses `q` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:38: error: invalid-free: frees `p`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:38: error: invalid-free: frees `p`, which may not be the start of an allocation`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_swap_false_alarm.c:41: error: leak: `swapper` may return while it still owns an allocation that its `ensures` does not hand back`
- mj2: exit 1, 9 s
    - `heap_loop_swap_false_alarm.c:33: error: lifetime: uses `p` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:34: error: lifetime: uses `q` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:38: error: invalid-free: frees `p`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:41: error: leak: `swapper` may return while it still owns an allocation that its `ensures` does not hand back`

### fa/heap_loop_swap_false_alarm.c23
- today: exit 1, 15 s
    - `heap_loop_swap_false_alarm.c:33: error: lifetime: uses `p` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:34: error: lifetime: uses `q` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:38: error: invalid-free: frees `p`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_swap_false_alarm.c:41: error: leak: `swapper` may return while it still owns an allocation that its `ensures` does not hand back`
- eh2: exit 1, 16 s
    - `heap_loop_swap_false_alarm.c:33: error: lifetime: uses `p` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:34: error: lifetime: uses `q` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:38: error: invalid-free: frees `p`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:38: error: invalid-free: frees `p`, which may not be the start of an allocation`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `heap_loop_swap_false_alarm.c:41: error: leak: `swapper` may return while it still owns an allocation that its `ensures` does not hand back`
- mj2: exit 1, 9 s
    - `heap_loop_swap_false_alarm.c:33: error: lifetime: uses `p` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:34: error: lifetime: uses `q` after the object it points to may have ended`
    - `heap_loop_swap_false_alarm.c:38: error: invalid-free: frees `p`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:39: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `heap_loop_swap_false_alarm.c:41: error: leak: `swapper` may return while it still owns an allocation that its `ensures` does not hand back`

### fa/loop_written_moved_owns_false_alarm.c++20
- today: exit 1, 10 s
    - `loop_written_moved_owns_false_alarm.c:27: error: permission: an iteration of this loop ends without owning `*q`, which its invariant needs`
    - `loop_written_moved_owns_false_alarm.c:27: error: permission: an iteration of this loop ends without owning `*r`, which its invariant needs`
    - `loop_written_moved_owns_false_alarm.c:28: error: permission: returns without owning `*a`, which its contract promises`
- eh2: exit 1, 10 s
    - `loop_written_moved_owns_false_alarm.c:27: error: permission: an iteration of this loop ends without owning `*q`, which its invariant needs`
    - `loop_written_moved_owns_false_alarm.c:27: error: permission: an iteration of this loop ends without owning `*r`, which its invariant needs`
    - `loop_written_moved_owns_false_alarm.c:28: error: permission: returns without owning `*a`, which its contract promises`
- mj2: exit 3, 6 s
    - `cerastes: error: loop_written_moved_owns_false_alarm.c:19: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant p_b__1 != null ==> acc(lvloc(block_of(p_b__1)).lv, kl_p_b__1__0) might not hold on entry. There might be insufficient permission to access lvloc(block_of(p_b__1)).lv (program.vpr@120.15--120.81))`

### fa/loop_written_moved_owns_false_alarm.c23
- today: exit 1, 10 s
    - `loop_written_moved_owns_false_alarm.c:27: error: permission: an iteration of this loop ends without owning `*q`, which its invariant needs`
    - `loop_written_moved_owns_false_alarm.c:27: error: permission: an iteration of this loop ends without owning `*r`, which its invariant needs`
    - `loop_written_moved_owns_false_alarm.c:28: error: permission: returns without owning `*a`, which its contract promises`
- eh2: exit 1, 10 s
    - `loop_written_moved_owns_false_alarm.c:27: error: permission: an iteration of this loop ends without owning `*q`, which its invariant needs`
    - `loop_written_moved_owns_false_alarm.c:27: error: permission: an iteration of this loop ends without owning `*r`, which its invariant needs`
    - `loop_written_moved_owns_false_alarm.c:28: error: permission: returns without owning `*a`, which its contract promises`
- mj2: exit 3, 6 s
    - `cerastes: error: loop_written_moved_owns_false_alarm.c:21: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant p_b__1 != null ==> acc(lvloc(block_of(p_b__1)).lv, kl_p_b__1__0) might not hold on entry. There might be insufficient permission to access lvloc(block_of(p_b__1)).lv (program.vpr@120.15--120.81))`

### fa/owning_field_loop_chain_cell_write_false_alarm.c++20
- today: exit 1, 69 s
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `a.b` points to, without owning it`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the loop needs owning field `a.b` to point to a block the function holds, or to be null`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:57: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`
- eh2: exit 1, 68 s
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `a.b` points to, without owning it`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the loop needs owning field `a.b` to point to a block the function holds, or to be null`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:57: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`
- mj2: exit 3, 19 s
    - `cerastes: error: Silicon reported if.failed at line 487 of the program, which the position map does not explain: Conditional statement might fail. There might be insufficient permission to access loc(block_of(t__20), -1).tok (program.vpr@487.9--487.111)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `a.b` points to, without owning it`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:57: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`

### fa/owning_field_loop_chain_cell_write_false_alarm.c23
- today: exit 1, 68 s
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `a.b` points to, without owning it`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the loop needs owning field `a.b` to point to a block the function holds, or to be null`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:57: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`
- eh2: exit 1, 68 s
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `a.b` points to, without owning it`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the loop needs owning field `a.b` to point to a block the function holds, or to be null`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:57: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`
- mj2: exit 3, 19 s
    - `cerastes: error: Silicon reported if.failed at line 487 of the program, which the position map does not explain: Conditional statement might fail. There might be insufficient permission to access loc(block_of(t__20), -1).tok (program.vpr@487.9--487.111)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:48: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:55: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `a.b` points to, without owning it`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_cell_write_false_alarm.c:56: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_cell_write_false_alarm.c:57: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`

### fa/owning_field_loop_chain_null_owner_false_alarm.c++20
- today: exit 1, 22 s
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_null_owner_false_alarm.c:36: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`
- eh2: exit 1, 22 s
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_null_owner_false_alarm.c:36: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`
- mj2: exit 3, 11 s
    - `cerastes: error: Silicon reported assignment.failed at line 368 of the program, which the position map does not explain: Assignment might fail. There might be insufficient permission to access loc(member(v_a__0, 0), 0).v_ptr_struct_0_leaf (program.vpr@368.5--368.155)`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_null_owner_false_alarm.c:36: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`

### fa/owning_field_loop_chain_null_owner_false_alarm.c23
- today: exit 1, 23 s
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_null_owner_false_alarm.c:36: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`
- eh2: exit 1, 23 s
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_null_owner_false_alarm.c:36: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`
- mj2: exit 3, 11 s
    - `cerastes: error: Silicon reported assignment.failed at line 368 of the program, which the position map does not explain: Assignment might fail. There might be insufficient permission to access loc(member(v_a__0, 0), 0).v_ptr_struct_0_leaf (program.vpr@368.5--368.155)`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x` without owning all of it: `*(a.b)->x` is not owned here`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_field_loop_chain_null_owner_false_alarm.c:35: error: invalid-free: frees `(a.b)->x`, which may not be the start of an allocation`
    - `owning_field_loop_chain_null_owner_false_alarm.c:36: error: invalid-free: frees `a.b`, which may already be freed or may not be an allocation (a local, a global or a member)`

### fa/owning_field_loop_struct_copy_int_false_alarm.c++20
- today: exit 1, 15 s
    - `owning_field_loop_struct_copy_int_false_alarm.c:34: error: uninitialized: an iteration of this loop may end with `s.data` having no value, though it had one when the loop began`
- eh2: exit 1, 15 s
    - `owning_field_loop_struct_copy_int_false_alarm.c:34: error: uninitialized: an iteration of this loop may end with `s.data` having no value, though it had one when the loop began`
- mj2: exit 1, 11 s
    - `owning_field_loop_struct_copy_int_false_alarm.c:34: error: lifetime: the address of `t` may still be in use when its lifetime ends`
    - `owning_field_loop_struct_copy_int_false_alarm.c:34: error: uninitialized: an iteration of this loop may end with `s.data` having no value, though it had one when the loop began`

### fa/owning_field_loop_struct_copy_int_false_alarm.c23
- today: exit 1, 14 s
    - `owning_field_loop_struct_copy_int_false_alarm.c:34: error: uninitialized: an iteration of this loop may end with `s.data` having no value, though it had one when the loop began`
- eh2: exit 1, 15 s
    - `owning_field_loop_struct_copy_int_false_alarm.c:34: error: uninitialized: an iteration of this loop may end with `s.data` having no value, though it had one when the loop began`
- mj2: exit 1, 10 s
    - `owning_field_loop_struct_copy_int_false_alarm.c:34: error: lifetime: the address of `t` may still be in use when its lifetime ends`
    - `owning_field_loop_struct_copy_int_false_alarm.c:34: error: uninitialized: an iteration of this loop may end with `s.data` having no value, though it had one when the loop began`

### fa/owning_global_leaf_replace_member_false_alarm.c++20
- today: exit 1, 227 s
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x` without owning all of it: `*(ga.b)->x` is not owned here`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may not be the start of an allocation`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: uninitialized: `(ga.b)->x` may be read here before it is given a value`
    - `owning_global_leaf_replace_member_false_alarm.c:51: error: lifetime: uses `ga.b` after the object it points to may have ended`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: an iteration of this loop ends without the permission to `*ga.b->x` that it began with`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `ga.b` points to, without owning it`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the invariant of this loop owns `ga.b`, which may be `*ga.b->x``
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the loop needs owning field `ga.b` to point to a block the function holds, or to be null`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: leak: `churn` may return while it still owns an allocation that its `ensures` does not hand back`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns `ga.b` and `ga.b->x` as owned allocations, but they may be the same object`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns without owning the whole allocation `ga.b->x` points to, which its contract promises`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->k` without a value, but its contract promises the whole allocation with its contents`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->x` without a value, but its contract promises the whole allocation with its contents`
- eh2: exit 1, 250 s
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x` without owning all of it: `*(ga.b)->x` is not owned here`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may not be the start of an allocation`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: uninitialized: `(ga.b)->x` may be read here before it is given a value`
    - `owning_global_leaf_replace_member_false_alarm.c:51: error: lifetime: uses `ga.b` after the object it points to may have ended`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: an iteration of this loop ends without the permission to `*ga.b->x` that it began with`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `ga.b` points to, without owning it`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the invariant of this loop owns `ga.b`, which may be `*ga.b->x``
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the loop needs owning field `ga.b` to point to a block the function holds, or to be null`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: leak: `churn` may return while it still owns an allocation that its `ensures` does not hand back`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns `ga.b` and `ga.b->x` as owned allocations, but they may be the same object`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns without owning the whole allocation `ga.b->x` points to, which its contract promises`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->k` without a value, but its contract promises the whole allocation with its contents`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->x` without a value, but its contract promises the whole allocation with its contents`
- mj2: exit 3, 113 s
    - `cerastes: error: Silicon reported assignment.failed at line 490 of the program, which the position map does not explain: Assignment might fail. There might be insufficient permission to access loc(member(loc(GB_ga__0(), 0), 0), 0).v_ptr_struct_0_mid (program.vpr@490.5--490.352)`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: uninitialized: `(ga.b)->x` may be read here before it is given a value`
    - `owning_global_leaf_replace_member_false_alarm.c:50: error: permission: writes `n->k` without owning it: the object it points to may have ended, or `n` may be one past the end of its object`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: leak: `churn` may return while it still owns an allocation that its `ensures` does not hand back`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns without owning the whole allocation `ga.b->x` points to, which its contract promises`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->k` without a value, but its contract promises the whole allocation with its contents`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->x` without a value, but its contract promises the whole allocation with its contents`

### fa/owning_global_leaf_replace_member_false_alarm.c23
- today: exit 1, 228 s
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x` without owning all of it: `*(ga.b)->x` is not owned here`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may not be the start of an allocation`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: uninitialized: `(ga.b)->x` may be read here before it is given a value`
    - `owning_global_leaf_replace_member_false_alarm.c:51: error: lifetime: uses `ga.b` after the object it points to may have ended`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: an iteration of this loop ends without the permission to `*ga.b->x` that it began with`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `ga.b` points to, without owning it`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the invariant of this loop owns `ga.b`, which may be `*ga.b->x``
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the loop needs owning field `ga.b` to point to a block the function holds, or to be null`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: leak: `churn` may return while it still owns an allocation that its `ensures` does not hand back`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns `ga.b` and `ga.b->x` as owned allocations, but they may be the same object`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns without owning the whole allocation `ga.b->x` points to, which its contract promises`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->k` without a value, but its contract promises the whole allocation with its contents`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->x` without a value, but its contract promises the whole allocation with its contents`
- eh2: exit 1, 250 s
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x` without owning all of it: `*(ga.b)->x` is not owned here`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may not be the start of an allocation`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: uninitialized: `(ga.b)->x` may be read here before it is given a value`
    - `owning_global_leaf_replace_member_false_alarm.c:51: error: lifetime: uses `ga.b` after the object it points to may have ended`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: an iteration of this loop ends without the permission to `*ga.b->x` that it began with`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the invariant of this loop needs, at the end of an iteration, to own the whole allocation `ga.b` points to, without owning it`
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the invariant of this loop owns `ga.b`, which may be `*ga.b->x``
    - `owning_global_leaf_replace_member_false_alarm.c:57: error: permission: the loop needs owning field `ga.b` to point to a block the function holds, or to be null`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: leak: `churn` may return while it still owns an allocation that its `ensures` does not hand back`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns `ga.b` and `ga.b->x` as owned allocations, but they may be the same object`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns without owning the whole allocation `ga.b->x` points to, which its contract promises`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->k` without a value, but its contract promises the whole allocation with its contents`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->x` without a value, but its contract promises the whole allocation with its contents`
- mj2: exit 3, 112 s
    - `cerastes: error: Silicon reported assignment.failed at line 490 of the program, which the position map does not explain: Assignment might fail. There might be insufficient permission to access loc(member(loc(GB_ga__0(), 0), 0), 0).v_ptr_struct_0_mid (program.vpr@490.5--490.352)`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: invalid-free: frees `(ga.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_global_leaf_replace_member_false_alarm.c:45: error: uninitialized: `(ga.b)->x` may be read here before it is given a value`
    - `owning_global_leaf_replace_member_false_alarm.c:50: error: permission: writes `n->k` without owning it: the object it points to may have ended, or `n` may be one past the end of its object`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: leak: `churn` may return while it still owns an allocation that its `ensures` does not hand back`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: permission: returns without owning the whole allocation `ga.b->x` points to, which its contract promises`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->k` without a value, but its contract promises the whole allocation with its contents`
    - `owning_global_leaf_replace_member_false_alarm.c:58: error: uninitialized: returns `ga.b->x` without a value, but its contract promises the whole allocation with its contents`

### fa/owning_global_leaf_replace_struct_false_alarm.c++20
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 116 s
    - `cerastes: error: Silicon reported assignment.failed at line 548 of the program, which the position map does not explain: Assignment might fail. There might be insufficient permission to access loc(member(loc(GB_ga__0(), 0), 0), 0).v_ptr_struct_0_mid (program.vpr@548.5--548.352)`
    - `owning_global_leaf_replace_struct_false_alarm.c:47: error: invalid-free: frees `(ga.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_global_leaf_replace_struct_false_alarm.c:47: error: uninitialized: `(ga.b)->x` may be read here before it is given a value`
    - `owning_global_leaf_replace_struct_false_alarm.c:52: error: permission: writes `n->k` without owning it: the object it points to may have ended, or `n` may be one past the end of its object`
    - `owning_global_leaf_replace_struct_false_alarm.c:60: error: leak: owning field `t.b` still holds its block`
    - `owning_global_leaf_replace_struct_false_alarm.c:60: error: lifetime: the address of `t` may still be in use when its lifetime ends`
    - `owning_global_leaf_replace_struct_false_alarm.c:63: error: leak: `churn` may return while it still owns an allocation that its `ensures` does not hand back`
    - `owning_global_leaf_replace_struct_false_alarm.c:63: error: permission: returns without owning the whole allocation `ga.b->x` points to, which its contract promises`
    - `owning_global_leaf_replace_struct_false_alarm.c:63: error: uninitialized: returns `ga.b->k` without a value, but its contract promises the whole allocation with its contents`
    - `owning_global_leaf_replace_struct_false_alarm.c:63: error: uninitialized: returns `ga.b->x` without a value, but its contract promises the whole allocation with its contents`

### fa/owning_global_leaf_replace_struct_false_alarm.c23
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 118 s
    - `cerastes: error: Silicon reported assignment.failed at line 548 of the program, which the position map does not explain: Assignment might fail. There might be insufficient permission to access loc(member(loc(GB_ga__0(), 0), 0), 0).v_ptr_struct_0_mid (program.vpr@548.5--548.352)`
    - `owning_global_leaf_replace_struct_false_alarm.c:47: error: invalid-free: frees `(ga.b)->x`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `owning_global_leaf_replace_struct_false_alarm.c:47: error: uninitialized: `(ga.b)->x` may be read here before it is given a value`
    - `owning_global_leaf_replace_struct_false_alarm.c:52: error: permission: writes `n->k` without owning it: the object it points to may have ended, or `n` may be one past the end of its object`
    - `owning_global_leaf_replace_struct_false_alarm.c:60: error: leak: owning field `t.b` still holds its block`
    - `owning_global_leaf_replace_struct_false_alarm.c:60: error: lifetime: the address of `t` may still be in use when its lifetime ends`
    - `owning_global_leaf_replace_struct_false_alarm.c:63: error: leak: `churn` may return while it still owns an allocation that its `ensures` does not hand back`
    - `owning_global_leaf_replace_struct_false_alarm.c:63: error: permission: returns without owning the whole allocation `ga.b->x` points to, which its contract promises`
    - `owning_global_leaf_replace_struct_false_alarm.c:63: error: uninitialized: returns `ga.b->k` without a value, but its contract promises the whole allocation with its contents`
    - `owning_global_leaf_replace_struct_false_alarm.c:63: error: uninitialized: returns `ga.b->x` without a value, but its contract promises the whole allocation with its contents`

### fa/pred_addr_getter_check_guard_false_alarm.c++20
- today: exit 1, 9 s
    - `pred_addr_getter_check_guard_false_alarm.c:82: error: lifetime: uses `head` after the object it points to may have ended`
- eh2: exit 1, 9 s
    - `pred_addr_getter_check_guard_false_alarm.c:82: error: lifetime: uses `head` after the object it points to may have ended`
- mj2: exit 1, 8 s
    - `pred_addr_getter_check_guard_false_alarm.c:52: error: invalid-free: frees `n` while a pointer to it may still be in use elsewhere`
    - `pred_addr_getter_check_guard_false_alarm.c:82: error: lifetime: uses `head` after the object it points to may have ended`

### fa/pred_addr_getter_check_guard_false_alarm.c23
- today: exit 1, 9 s
    - `pred_addr_getter_check_guard_false_alarm.c:82: error: lifetime: uses `head` after the object it points to may have ended`
- eh2: exit 1, 8 s
    - `pred_addr_getter_check_guard_false_alarm.c:82: error: lifetime: uses `head` after the object it points to may have ended`
- mj2: exit 1, 8 s
    - `pred_addr_getter_check_guard_false_alarm.c:52: error: invalid-free: frees `n` while a pointer to it may still be in use elsewhere`
    - `pred_addr_getter_check_guard_false_alarm.c:82: error: lifetime: uses `head` after the object it points to may have ended`

### fa/struct_array_loop_owner_member_reassign_false_alarm.c++20
- today: exit 1, 54 s
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may not be the start of an allocation`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `r->q->a` that it began with`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:40: error: permission: returns without owning the whole allocation `r->q` points to, which its contract promises`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:41: error: leak: `refill_q` may return while it still owns an allocation that its `ensures` does not hand back`
- eh2: exit 1, 54 s
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may not be the start of an allocation`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `r->q->a` that it began with`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:40: error: permission: returns without owning the whole allocation `r->q` points to, which its contract promises`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:41: error: leak: `refill_q` may return while it still owns an allocation that its `ensures` does not hand back`
- mj2: exit 3, 21 s
    - `cerastes: error: Silicon's output is not a banner and one verdict (unexpected line: Prover warning: WARNING: (55238,19): 'not' cannot be used in patterns.) (exit status 1)`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may not be the start of an allocation`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `r->q->a` that it began with`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:40: error: permission: returns without owning the whole allocation `r->q` points to, which its contract promises`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:41: error: leak: `refill_q` may return while it still owns an allocation that its `ensures` does not hand back`

### fa/struct_array_loop_owner_member_reassign_false_alarm.c23
- today: exit 1, 54 s
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may not be the start of an allocation`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `r->q->a` that it began with`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:40: error: permission: returns without owning the whole allocation `r->q` points to, which its contract promises`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:41: error: leak: `refill_q` may return while it still owns an allocation that its `ensures` does not hand back`
- eh2: exit 1, 54 s
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may not be the start of an allocation`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `r->q->a` that it began with`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:40: error: permission: returns without owning the whole allocation `r->q` points to, which its contract promises`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:41: error: leak: `refill_q` may return while it still owns an allocation that its `ensures` does not hand back`
- mj2: exit 3, 22 s
    - `cerastes: error: Silicon's output is not a banner and one verdict (unexpected line: Prover warning: WARNING: (55545,19): 'not' cannot be used in patterns.) (exit status 1)`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:36: error: invalid-free: frees `r->q`, which may not be the start of an allocation`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:39: error: permission: an iteration of this loop ends without the permission to `r->q->a` that it began with`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:40: error: permission: returns without owning the whole allocation `r->q` points to, which its contract promises`
    - `struct_array_loop_owner_member_reassign_false_alarm.c:41: error: leak: `refill_q` may return while it still owns an allocation that its `ensures` does not hand back`

### fa23/vlibc_alloc_loop_replace_false_alarm.c23
- today: exit 1, 26 s
    - `vlibc_alloc_loop_replace_false_alarm.c:37: error: invalid-free: frees `q` with `vlibc_free`, but it may be a block of the platform's allocator`
    - `vlibc_alloc_loop_replace_false_alarm.c:37: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `vlibc_alloc_loop_replace_false_alarm.c:37: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `vlibc_alloc_loop_replace_false_alarm.c:40: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `vlibc_alloc_loop_replace_false_alarm.c:40: error: permission: an iteration of this loop ends with `*q` holding something other than what it began with`
    - `vlibc_alloc_loop_replace_false_alarm.c:40: error: permission: an iteration of this loop ends without the permission to `*q` that it began with`
    - `vlibc_alloc_loop_replace_false_alarm.c:42: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `vlibc_alloc_loop_replace_false_alarm.c:42: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `vlibc_alloc_loop_replace_false_alarm.c:44: error: leak: `mixed` may return while it still owns an allocation that its `ensures` does not hand back`
- eh2: exit 1, 26 s
    - `vlibc_alloc_loop_replace_false_alarm.c:37: error: invalid-free: frees `q` with `vlibc_free`, but it may be a block of the platform's allocator`
    - `vlibc_alloc_loop_replace_false_alarm.c:37: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `vlibc_alloc_loop_replace_false_alarm.c:37: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `vlibc_alloc_loop_replace_false_alarm.c:40: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `vlibc_alloc_loop_replace_false_alarm.c:40: error: permission: an iteration of this loop ends with `*q` holding something other than what it began with`
    - `vlibc_alloc_loop_replace_false_alarm.c:40: error: permission: an iteration of this loop ends without the permission to `*q` that it began with`
    - `vlibc_alloc_loop_replace_false_alarm.c:42: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `vlibc_alloc_loop_replace_false_alarm.c:42: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `vlibc_alloc_loop_replace_false_alarm.c:44: error: leak: `mixed` may return while it still owns an allocation that its `ensures` does not hand back`
- mj2: exit 1, 16 s
    - `vlibc_alloc_loop_replace_false_alarm.c:37: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `vlibc_alloc_loop_replace_false_alarm.c:40: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration`
    - `vlibc_alloc_loop_replace_false_alarm.c:42: error: invalid-free: frees `q`, which may already be freed or may not be an allocation (a local, a global or a member)`
    - `vlibc_alloc_loop_replace_false_alarm.c:42: error: invalid-free: frees `q`, which may not be the start of an allocation`
    - `vlibc_alloc_loop_replace_false_alarm.c:44: error: leak: `mixed` may return while it still owns an allocation that its `ensures` does not hand back`

### c1/c1_reads4.c++20
- today: exit 0, 123 s
- eh2: exit 0, 140 s
- mj2: exit 3, 17 s
    - `cerastes: error: c1_reads4.c:17: internal check: Silicon's own check of the precondition of `sum` (cerastes bug: The precondition of method f_sum__0 might not hold. There might be insufficient permission to access v_a__0.v_int (program.vpr@234.3--234.1063))`

### c1/c1_reads4.c23
- today: exit 0, 124 s
- eh2: exit 0, 139 s
- mj2: exit 3, 16 s
    - `cerastes: error: c1_reads4.c:17: internal check: Silicon's own check of the precondition of `sum` (cerastes bug: The precondition of method f_sum__0 might not hold. There might be insufficient permission to access v_a__0.v_int (program.vpr@234.3--234.1063))`

### c1/c1_reads4_loop.c++20
- today: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 70 s
    - `cerastes: error: c1_reads4_loop.c:10: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant p_a__0 != null ==> acc(p_a__0.v_int, kv_p_a__0__0) && acc(p_a__0.d_int, kd_p_a__0__0) might not hold on entry. There might be insufficient permission to access p_a__0.v_int (program.vpr@277.15--277.104))`

### c1/c1_reads4_loop.c23
- today: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 62 s
    - `cerastes: error: c1_reads4_loop.c:12: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant p_a__0 != null ==> acc(p_a__0.v_int, kv_p_a__0__0) && acc(p_a__0.d_int, kd_p_a__0__0) might not hold on entry. There might be insufficient permission to access p_a__0.v_int (program.vpr@277.15--277.104))`

### c1/c1_reads5.c++20
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 36 s
    - `cerastes: error: c1_reads5.c:17: internal check: Silicon's own check of the precondition of `sum` (cerastes bug: The precondition of method f_sum__0 might not hold. There might be insufficient permission to access v_a__0.v_int (program.vpr@293.3--293.1324))`

### c1/c1_reads5.c23
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 47 s
    - `cerastes: error: c1_reads5.c:17: internal check: Silicon's own check of the precondition of `sum` (cerastes bug: The precondition of method f_sum__0 might not hold. There might be insufficient permission to access v_a__0.v_int (program.vpr@293.3--293.1324))`

### c1/c1_reads6.c++20
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 62 s
    - `cerastes: error: c1_reads6.c:17: internal check: Silicon's own check of the precondition of `sum` (cerastes bug: The precondition of method f_sum__0 might not hold. There might be insufficient permission to access v_a__0.v_int (program.vpr@358.3--358.1585))`

### c1/c1_reads6.c23
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 62 s
    - `cerastes: error: c1_reads6.c:17: internal check: Silicon's own check of the precondition of `sum` (cerastes bug: The precondition of method f_sum__0 might not hold. There might be insufficient permission to access v_a__0.v_int (program.vpr@358.3--358.1585))`

### c1/c1_reads6_wrong.c++20
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 118 s
    - `cerastes: error: c1_reads6_wrong.c:17: internal check: Silicon's own check of the precondition of `sum` (cerastes bug: The precondition of method f_sum__0 might not hold. There might be insufficient permission to access v_a__0.v_int (program.vpr@358.3--358.1585))`

### c1/c1_reads6_wrong.c23
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 275 s
    - `cerastes: error: c1_reads6_wrong.c:17: internal check: Silicon's own check of the precondition of `sum` (cerastes bug: The precondition of method f_sum__0 might not hold. There might be insufficient permission to access v_a__0.v_int (program.vpr@358.3--358.1585))`

### c1c2/c2_params_drop.c++20
- today: exit 0, 51 s
- eh2: exit 0, 54 s
- mj2: exit 3, 8 s
    - `cerastes: error: c2_params_drop.c:10: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant p_pa__0 != null ==> acc(lvloc(block_of(p_pa__0)).lv, kl_p_pa__0__0) might not hold on entry. There might be insufficient permission to access lvloc(block_of(p_pa__0)).lv (program.vpr@213.15--213.84))`

### c1c2/c2_params_drop.c23
- today: exit 0, 59 s
- eh2: exit 0, 57 s
- mj2: exit 3, 10 s
    - `cerastes: error: c2_params_drop.c:12: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant p_pa__0 != null ==> acc(lvloc(block_of(p_pa__0)).lv, kl_p_pa__0__0) might not hold on entry. There might be insufficient permission to access lvloc(block_of(p_pa__0)).lv (program.vpr@213.15--213.84))`

### c1c2/c2_params_quiet.c++20
- today: exit 0, 43 s
- eh2: exit 0, 34 s
- mj2: exit 3, 8 s
    - `cerastes: error: c2_params_quiet.c:10: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant p_pa__0 != null ==> acc(lvloc(block_of(p_pa__0)).lv, kl_p_pa__0__0) might not hold on entry. There might be insufficient permission to access lvloc(block_of(p_pa__0)).lv (program.vpr@195.15--195.84))`

### c1c2/c2_params_quiet.c23
- today: exit 0, 15 s
- eh2: exit 0, 22 s
- mj2: exit 3, 8 s
    - `cerastes: error: c2_params_quiet.c:12: internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant p_pa__0 != null ==> acc(lvloc(block_of(p_pa__0)).lv, kl_p_pa__0__0) might not hold on entry. There might be insufficient permission to access lvloc(block_of(p_pa__0)).lv (program.vpr@195.15--195.84))`

### c4/four_outputs_no_verdict.c++20
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 44 s
    - `cerastes: error: four_outputs_no_verdict.c:47: internal check: Silicon's own check of the precondition of `get_live` (cerastes bug: The precondition of method f_get_live__3 might not hold. There might be insufficient permission to access lvloc(block_of(loc(GB_use__s__0(), 0))).lv (program.vpr@137.3--137.84))`

### c4/four_outputs_no_verdict.c23
- today: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 19 s
    - `cerastes: error: four_outputs_no_verdict.c:47: internal check: Silicon's own check of the precondition of `get_live` (cerastes bug: The precondition of method f_get_live__3 might not hold. There might be insufficient permission to access lvloc(block_of(loc(GB_use__s__0(), 0))).lv (program.vpr@137.3--137.84))`

### c4/i01_owning_both_correct.c++20
- today: exit 3, 302 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 302 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 1, 161 s
    - `i01_owning_both_correct.c:11: error: permission: returns without owning the `static` local `s` of `next2`, which its contract promises`
    - `i01_owning_both_correct.c:17: error: permission: returns without owning the `static` local `s` of `next2`, which its contract promises`
    - `i01_owning_both_correct.c:19: error: permission: calls `fire`, which needs to own the `static` local `s` of `next2`, without owning it`
    - `i01_owning_both_correct.c:19: error: permission: calls `next2`, which needs to own the `static` local `s` of `next2`, without owning it`
    - `i01_owning_both_correct.c:19: error: permission: returns without owning the `static` local `s` of `next2`, which its contract promises`

### cost/call_struct2_cell_R.c++20
- today: exit 0, 110 s
- eh2: exit 0, 81 s
- mj2: exit 3, 8 s
    - `cerastes: error: call_struct2_cell_R.c:29: internal check: Silicon's own check of the precondition of `keep_slot` (cerastes bug: The precondition of method f_keep_slot__1 might not hold. There might be insufficient permission to access lvloc(block_of(loc(member(loc(block_of(v_p__0), offset_of(v_p__0) + 1), 1), 0))).lv (program.vpr@191.3--191.913))`

### cost/call_struct2_cell_R.c23
- today: exit 0, 131 s
- eh2: exit 0, 82 s
- mj2: exit 3, 11 s
    - `cerastes: error: call_struct2_cell_R.c:29: internal check: Silicon's own check of the precondition of `keep_slot` (cerastes bug: The precondition of method f_keep_slot__1 might not hold. There might be insufficient permission to access lvloc(block_of(loc(member(loc(block_of(v_p__0), offset_of(v_p__0) + 1), 1), 0))).lv (program.vpr@191.3--191.913))`

### cost/call_struct2_cell_Wa.c++20
- today: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 8 s
    - `cerastes: error: call_struct2_cell_Wa.c:29: internal check: Silicon's own check of the precondition of `keep_slot` (cerastes bug: The precondition of method f_keep_slot__1 might not hold. There might be insufficient permission to access lvloc(block_of(loc(member(loc(block_of(v_p__0), offset_of(v_p__0) + 1), 1), 0))).lv (program.vpr@191.3--191.913))`

### cost/call_struct2_cell_Wa.c23
- today: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 8 s
    - `cerastes: error: call_struct2_cell_Wa.c:29: internal check: Silicon's own check of the precondition of `keep_slot` (cerastes bug: The precondition of method f_keep_slot__1 might not hold. There might be insufficient permission to access lvloc(block_of(loc(member(loc(block_of(v_p__0), offset_of(v_p__0) + 1), 1), 0))).lv (program.vpr@191.3--191.913))`

### cost/d6s.c++20
- today: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 10 s
    - `cerastes: error: d6s.c:15: internal check: Silicon's own check of the precondition of `gives` (cerastes bug: The precondition of method f_gives__1 might not hold. There might be insufficient permission to access lvloc(block_of(t__0)).lv (program.vpr@303.3--303.25))`
    - `d6s.c:15: error: permission: calls `gives`, which needs to own `*h->q`, without owning it`

### cost/d6s.c23
- today: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 301 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 3, 11 s
    - `cerastes: error: d6s.c:15: internal check: Silicon's own check of the precondition of `gives` (cerastes bug: The precondition of method f_gives__1 might not hold. There might be insufficient permission to access lvloc(block_of(t__0)).lv (program.vpr@303.3--303.25))`
    - `d6s.c:15: error: permission: calls `gives`, which needs to own `*h->q`, without owning it`

### cost/j06t.c++20
- today: exit 1, 236 s
    - `j06t.c:21: error: precondition: the precondition of `ghead` may not hold`
- eh2: exit 1, 91 s
    - `j06t.c:21: error: precondition: the precondition of `ghead` may not hold`
- mj2: exit 3, 8 s
    - `cerastes: error: j06t.c:20: internal check: Silicon's own check of the precondition of `head` (cerastes bug: The precondition of method f_head__1 might not hold. There might be insufficient permission to access lvloc(block_of(t__2)).lv (program.vpr@219.3--219.32))`

### cost/j06t.c23
- today: exit 1, 239 s
    - `j06t.c:21: error: precondition: the precondition of `ghead` may not hold`
- eh2: exit 1, 91 s
    - `j06t.c:21: error: precondition: the precondition of `ghead` may not hold`
- mj2: exit 3, 8 s
    - `cerastes: error: j06t.c:20: internal check: Silicon's own check of the precondition of `head` (cerastes bug: The precondition of method f_head__1 might not hold. There might be insufficient permission to access lvloc(block_of(t__2)).lv (program.vpr@219.3--219.32))`

### cost/l1.c23
- today: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 1, 274 s
    - `l1.c:17: error: overflow: signed `int` addition may overflow`
    - `l1.c:20: error: postcondition: the postcondition of `f` may not hold`
- mj2: exit 1, 136 s
    - `l1.c:17: error: overflow: signed `int` addition may overflow`
    - `l1.c:20: error: postcondition: the postcondition of `f` may not hold`

### cost/w8_writes_only.c23
- today: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- eh2: exit 3, 300 s
    - `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`
- mj2: exit 0, 296 s


## Measured again on the workstation (900 s limit, two runs beside each other)
```
l1 c23 eh2 run1 exit 1 140s
j06t c23 today run1 exit 1 113s
j06t c23 eh2 run1 exit 1 79s
w8_writes_only c23 today run1 exit 0 148s
w8_writes_only c23 eh2 run1 exit 0 169s
l1 c23 today run1 exit 3 900s
l1 c23 eh2 run2 exit 1 278s
j06t c23 today run2 exit 1 176s
j06t c23 eh2 run2 exit 1 75s
l1 c23 today run2 exit 3 901s
w8_writes_only c23 today run2 exit 0 217s
w8_writes_only c23 eh2 run2 exit 0 182s
```
