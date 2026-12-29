# T-P item (4): base (9591cb2729) and p0, seconds of the whole `cerastes verify`, 300 s limit, C mode unless said

Right answer: R `verified`, Wb one `check` in the body, Wa one `check` after the loop (the line numbers are the files'). `none` = no verdict (exit 3).
Reference: the same program without the keeping call on the base (`no keep`), since with it the base ends early in a false `permission`; for G the base itself.
Rule: new <= 1.5 x reference + 10 s. Over it: twice more on each side, minima (the runs are listed). Two-range programs: one run each.
Load: at most 8 runs of mine at once, the il-analyst 1 beside.

## C mode

| program | base (keep) | p0 (keep) | no keep (base) | rule |
|---|---|---|---|---|
| 01f_scalars_for_R | permission@22 2.8 | verified 3.6 | verified 3.3 | in |
| 01f_scalars_for_Wa | permission@22 2.9 | check@28 3.8 | check@28 3.2 | in |
| 01f_scalars_for_Wb | permission@22 2.9 | check@26 3.9 | check@26 3.3 | in |
| 01w_scalars_while_R | permission@20 2.8 | verified 3.6 | verified 3.0 | in |
| 01w_scalars_while_Wa | permission@20 2.8 | check@27 3.6 | check@27 3.1 | in |
| 01w_scalars_while_Wb | permission@20 2.8 | check@24 3.6 | check@24 3.1 | in |
| 02_offset_R | permission@19 2.8 | verified 3.3 | verified 2.9 | in |
| 02_offset_Wa | permission@19 2.8 | check@25 3.4 | check@25 3.0 | in |
| 02_offset_Wb | permission@19 2.8 | check@22 3.4 | check@22 3.0 | in |
| 03_string_R | permission@20 2.8 | verified 3.4 | verified 2.9 | in |
| 03_string_Wa | permission@20 2.9 | check@24 3.4 | check@24 2.9 | in |
| 03_string_Wb | permission@20 2.8 | check@21 3.4 | check@21 2.9 | in |
| 04a_struct2_R | permission@25 3.2 | verified 7.8 | verified 3.6 | in |
| 04a_struct2_Wa | permission@25 2.9 | check@32 8.9 | check@32 3.9 | in |
| 04a_struct2_Wb | permission@25 2.9 | check@29 10.0 | check@29 3.9 | in |
| 04b_struct3_R | permission@26 3.2 | verified 15.7 | verified 4.5 | in |
| 04b_struct3_Wa | permission@26 3.2 | check@33 229.3 | check@33 4.5 | OVER (p0 runs 229/179/152; no keep runs 4/6/4) |
| 04b_struct3_Wb | permission@26 3.2 | none 300.2 | check@30 5.2 | OVER (p0 runs none/none/none; no keep runs 5/6/6) |
| 05_rows_R | permission@20 2.9 | verified 4.4 | verified 3.6 | in |
| 05_rows_Wa | permission@20 3.2 | check@27 4.4 | check@27 5.0 | in |
| 05_rows_Wb | permission@20 4.4 | check@24 4.9 | check@24 4.0 | in |
| 06_matrix_R | permission@20 3.7 | verified 5.1 | verified 4.8 | in |
| 06_matrix_Wa | permission@20 4.0 | check@27 6.3 | check@27 5.5 | in |
| 06_matrix_Wb | permission@20 4.1 | check@24 6.4 | check@24 5.8 | in |
| 07a_part_one_R | permission@25 3.9 | verified 6.2 | verified 5.3 | in |
| 07a_part_one_Wa | permission@25 3.8 | check@32 6.7 | check@32 5.7 | in |
| 07a_part_one_Wb | permission@25 4.1 | check@29 7.5 | check@29 5.5 | in |
| 07b_part_two_R | permission@25 4.4 | verified 8.8 | verified 5.4 | in |
| 07b_part_two_Wa | permission@25 4.5 | check@32 10.0 | check@32 5.9 | in |
| 07b_part_two_Wb | permission@25 4.4 | check@29 11.0 | check@29 6.3 | in |
| 08a_guarded_n_R | permission@20 4.4 | verified 4.8 | verified 4.6 | in |
| 08a_guarded_n_Wa | permission@20 4.1 | check@27 5.1 | check@27 4.9 | in |
| 08a_guarded_n_Wb | permission@20 3.7 | check@24 5.8 | check@24 5.4 | in |
| 08b_guarded_flag_R | permission@20 4.3 | verified 6.1 | verified 5.1 | in |
| 08b_guarded_flag_Wa | permission@20 4.2 | check@27 6.3 | check@27 4.9 | in |
| 08b_guarded_flag_Wb | permission@20 4.4 | check@24 6.4 | check@24 5.0 | in |
| 09_heap_part_R | permission@30 5.1 | verified 6.3 | verified 5.5 | in |
| 09_heap_part_Wa | permission@30 5.0 | check@35 6.5 | check@35 5.9 | in |
| 09_heap_part_Wb | permission@30 4.9 | check@32 6.6 | check@32 6.0 | in |
| 10_written_atom_R | rejected 0.1 | rejected 0.1 | - | rejected (finding) |
| 10_written_atom_Wa | rejected 0.1 | rejected 0.1 | - | rejected (finding) |
| 10_written_atom_Wb | rejected 0.1 | rejected 0.1 | - | rejected (finding) |
| 11_main_argv_R | permission@21 4.3 | verified 5.3 | verified 5.2 | in |
| 11_main_argv_Wa | permission@21 4.3 | check@28 5.3 | check@29 5.2 | in |
| 11_main_argv_Wb | permission@21 4.5 | check@25 5.1 | check@26 4.9 | in |
| 12_nested_R | permission@20 4.7 | verified 7.8 | verified 5.7 | in |
| 12_nested_Wa | permission@20 4.4 | check@30 8.3 | check@30 5.6 | in |
| 12_nested_Wb | permission@20 4.8 | check@24 7.4 | check@24 5.4 | in |
| 13_lend_in_body_R | permission@28 4.2 | verified 6.0 | verified 4.8 | in |
| 13_lend_in_body_Wa | permission@28 4.2 | check@34 7.1 | check@34 5.2 | in |
| 13_lend_in_body_Wb | permission@28 4.3 | check@31 6.4 | check@31 5.4 | in |
| 14a_one_cell_R | permission@20 6.9 | verified 15.5 | verified 5.3 | in |
| 14a_one_cell_Wa | permission@20 6.8 | check@25 13.3 | check@25 5.1 | in |
| 14a_one_cell_Wb | permission@20 6.9 | check@22 15.8 | check@22 6.1 | in |
| 14b_two_cells_R | permission@20 55.9 | none 300.2 | verified 21.2 | OVER (p0 runs none/none/none; no keep runs 21/25/14) |
| 14b_two_cells_Wa | permission@20 56.2 | none 300.2 | check@25 23.8 | OVER (p0 runs none/none/none; no keep runs 24/27/16) |
| 14b_two_cells_Wb | permission@20 56.1 | none 300.2 | check@22 29.1 | OVER (p0 runs none/none/none; no keep runs 29/21/17) |
| 14c_two_ranges_R | permission@20 14.1 | permission@20 140.4 | verified 5.8 | OVER |
| 14c_two_ranges_Wa | permission@20 14.2 | none 300.2 | check@25 5.9 | OVER |
| 14c_two_ranges_Wb | permission@20 13.9 | none 300.2 | check@22 6.9 | OVER |
| 14d_owns_range_written_R | permission@20 3.2 | verified 9.7 | verified 4.9 | in |
| 14d_owns_range_written_Wa | permission@20 3.1 | check@25 10.9 | check@25 4.7 | in |
| 14d_owns_range_written_Wb | permission@20 3.1 | check@22 7.9 | check@22 4.6 | in |
| 14e_owns_cell_R | permission@20 2.9 | verified 5.5 | verified 3.8 | in |
| 14e_owns_cell_Wa | permission@20 2.9 | check@25 6.3 | check@25 4.0 | in |
| 14e_owns_cell_Wb | permission@20 2.9 | check@22 6.9 | check@22 4.2 | in |
| 15a_two_slots_R | permission@21 4.2 | verified 7.2 | verified 4.6 | in |
| 15a_two_slots_Wa | permission@21 4.6 | check@28 7.2 | check@28 4.7 | in |
| 15a_two_slots_Wb | permission@21 4.9 | check@25 6.8 | check@25 4.7 | in |
| 15b_slot_twice_R | permission@21 4.6 | verified 6.1 | verified 4.5 | in |
| 15b_slot_twice_Wa | permission@21 4.6 | check@28 6.4 | check@28 5.0 | in |
| 15b_slot_twice_Wb | permission@21 4.5 | check@25 6.3 | check@25 5.2 | in |
| 16a_given_away_R | permission@28 4.2 | permission@28 4.6 | - | in |
| 16b_owned_read_R | permission@19 4.0 | permission@19 4.3 | verified 4.5 | in |
| 16b_owned_read_Wa | permission@19 4.4 | permission@19 4.4 | check@26 4.7 | in |
| 16b_owned_read_Wb | permission@19 4.3 | permission@19 4.3 | check@23 4.3 | in |

## C++ mode (shapes 1, 4a, 5, 14a)

| program | base (keep) | p0 (keep) | no keep (base) | rule |
|---|---|---|---|---|
| 01w_scalars_while_R | permission@20 4.4 | verified 5.5 | verified 4.8 | in |
| 01w_scalars_while_Wa | permission@20 4.4 | check@27 5.3 | check@27 4.7 | in |
| 01w_scalars_while_Wb | permission@20 4.5 | check@24 5.5 | check@24 4.9 | in |
| 04a_struct2_R | permission@25 4.7 | verified 10.9 | verified 5.2 | in |
| 04a_struct2_Wa | permission@25 4.9 | check@32 10.7 | check@32 4.9 | in |
| 04a_struct2_Wb | permission@25 5.0 | check@29 11.5 | check@29 5.1 | in |
| 05_rows_R | permission@20 4.8 | verified 5.1 | verified 4.9 | in |
| 05_rows_Wa | permission@20 4.6 | check@27 5.1 | check@27 4.7 | in |
| 05_rows_Wb | permission@20 4.8 | check@24 5.1 | check@24 4.9 | in |
| 14a_one_cell_R | permission@20 3.1 | verified 6.6 | verified 3.9 | in |
| 14a_one_cell_Wa | permission@20 3.0 | check@25 10.0 | check@25 3.9 | in |
| 14a_one_cell_Wb | permission@20 3.1 | check@22 8.6 | check@22 4.0 | in |

## G (regression: all verify on the base)

| program | base | p0 | rule |
|---|---|---|---|
| g01_loop_then_keep | verified 2.9 | verified 3.0 | in |
| g02_return_in_loop | verified 3.1 | verified 3.3 | in |
| g03_break_in_loop | verified 3.6 | verified 3.6 | in |
| g04_two_ranges_return | verified 13.3 | verified 12.5 | in |
| g05_two_ranges_keep_after_field | verified 71.2 | none 300.2 | OVER |
| g06_array_members_return | verified 4.7 | verified 5.5 | in |
| g07_loop_in_other_branch | verified 3.0 | verified 3.0 | in |
| g08_nested_return_before_keep | verified 4.0 | verified 4.5 | in |
| g09_owned_written_before_keep | verified 2.9 | verified 2.8 | in |
| g10_cell_and_range_return | verified 7.0 | verified 7.7 | in |
| g11_guarded_return | verified 3.6 | verified 3.6 | in |

## Combined shapes (added to draw the rule; p0 against the same without the keep)

| program | p0 (keep) | no keep (base) | rule |
|---|---|---|---|
| c1_struct2_cell_R | verified 236.1 | verified 6.3 | OVER |
| c1_struct2_cell_Wa | check@29 80.9 | check@29 6.9 | OVER |
| c1_struct2_cell_Wb | check@26 74.2 | check@26 8.2 | OVER |
| c2_struct2_owns_range_R | verified 18.9 | verified 5.9 | OVER |
| c2_struct2_owns_range_Wa | check@29 30.0 | check@29 6.5 | OVER |
| c2_struct2_owns_range_Wb | check@26 55.2 | check@26 6.2 | OVER |
| c3_range_cell_owned_cell_R | none 300.2 | verified 8.2 | OVER |
| c3_range_cell_owned_cell_Wa | none 300.3 | check@24 8.8 | OVER |
| c3_range_cell_owned_cell_Wb | none 300.2 | check@21 9.8 | OVER |

## Calls, the code session 1 built (base binary 9591cb2729 only): a range of structures lent after a keeping call

| program | seconds and answer |
|---|---|
| call_struct2_keep_R | verified 9.0 |
| call_struct2_keep_Wa | check@33 12.0 |
| call_struct2_nk_R | verified 7.6 |
| call_struct2_nk_Wa | check@31 8.5 |
| call_struct3_keep_R | verified 13.2 |
| call_struct3_keep_Wa | check@34 99.7 |
| call_struct3_nk_R | verified 8.6 |
| call_struct3_nk_Wa | check@32 10.6 |

## Smoke probes on p0 (`assert !(C > 0)` after every least statement, S/tools/probe.py)

66 probes over the 25 R programs that verify on p0 (21 C, 4 C++): 66 of 66 reported, each by a Silicon run that finished. 14b, 14c, 16a, 16b R do not verify on p0 and were not probed; 10 is rejected.

Repeats (twice more): c2 p0 minima R 17.0, Wa 27.0, Wb 50.0 against 5.7, 6.0, 6.2 without the keep (R in, Wa and Wb over).
c1 and c3 ran once (6 to 30 times their reference, or no verdict).
call_struct3 Wa repeats: keep 102.1 / 102.4; no keep 7.4 / 7.3.

