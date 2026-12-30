# Lane V: VeriFast (0fb63506, bin/verifast of 2026-10-07) against cerastes (base 6a648313a2, frozen)

## Ports (26 over 23 originals)

VeriFast's command is testsuite.mysh's line (`verifast_both` runs it twice: the default prover and
`-prover redux`; this binary's default is Redux; both gave the same verdict everywhere). `ovf on`: the same without
`-disable_overflow_check`, where the line has it; for cell.c, which has no line and fails `-c` by an overflow, the run *without* the check.

| Port | Original (testsuite line) | VeriFast command | VeriFast | ovf on | cerastes c23 / c++20 | Twins: same line / statement / differ / none | Agreement |
|---|---|---|---|---|---|---|---|
| account.c | tutorial_solutions/account.c (439) | `verifast -c -disable_overflow_check` | verified (9) | verified (9) | verified (both) | 1 / 0 / 0 / 0 | same verdict (verified) |
| address_of_local.c | examples/address_of_local.c (94) | `verifast -c -disable_overflow_check -allow_should_fail` | verified (70); its 3 `should_fail` lines fail as marked (158, 174, 185) | fails at 5: Potential arithmetic underflow | lifetime@130, lifetime@137, lifetime@146 (both) | 0 / 0 / 0 / 0 | same verdict, same 3 lines through the map |
| byref.c | tutorial_solutions/byref.c (455) | `verifast -c -disable_overflow_check` | verified (58) | verified (58) | verified (both) | 2 / 2 / 0 / 0 | same verdict (verified) |
| call_in_struct_init.c | tests/call_in_struct_init.c (510) | `verifast -c` | verified (3) | - | verified (both) | 1 / 0 / 0 / 0 | same verdict (verified) |
| carrays.c | examples/carrays.c (274) | `verifast -c -allow_should_fail` | verified (11) | - | verified (both) | 2 / 0 / 0 / 0 | same verdict (verified) |
| cell.c | examples/cell.c (no line) | `verifast -c` | fails at 37: Potential arithmetic underflow | without: verified (28) | verified (both) | 2 / 5 / 0 / 0 | class overflow check: VeriFast verifies only without it; the port adds bounds in `requires` |
| deposit.c | tutorial_solutions/deposit.c (440) | `verifast -c -disable_overflow_check` | verified (13) | fails at 35: Potential arithmetic underflow | verified (both) | 1 / 0 / 0 / 0 | same verdict (verified); overflow class: with the check on VeriFast fails at 35, the port states bounds or a wider type |
| functions.c | examples/functions/functions.c (no line) | `verifast -c` | fails at 17: Duplicate datatype name. | - | verified (both) | 0 / 2 / 0 / 0 | class functions.c's duplicate name: VeriFast rejects the file; with 5 ghost names renamed it verifies only without the overflow check (verified (69)) |
| global_points_to_syntax.c | examples/global_points_to_syntax.c (185) | `verifast -disable_overflow_check` | verified (17) | fails at 19: Potential arithmetic underflow | verified (both) | 1 / 1 / 0 / 1 | same verdict (verified); overflow class: with the check on VeriFast fails at 19, the port states bounds or a wider type |
| globals.c | examples/globals.c (184) | `verifast -disable_overflow_check` | verified (17) | fails at 17: Potential arithmetic overflow | verified (both) | 1 / 2 / 0 / 0 | same verdict (verified); overflow class: with the check on VeriFast fails at 17, the port states bounds or a wider type |
| globals_heap.c | examples/globals.c (184) | `verifast -disable_overflow_check` | verified (17) | fails at 17: Potential arithmetic overflow | verified (both) | 1 / 0 / 0 / 0 | same verdict (verified); overflow class: with the check on VeriFast fails at 17, the port states bounds or a wider type |
| globals_struct.c | examples/globals.c (184) | `verifast -disable_overflow_check` | verified (17) | fails at 17: Potential arithmetic overflow | verified (both) | 1 / 0 / 0 / 0 | same verdict (verified); overflow class: with the check on VeriFast fails at 17, the port states bounds or a wider type |
| issue310.c | tests/issue310.c (no line) | `verifast -c` | verified (4) | - | verified (both) | 0 / 1 / 0 / 0 | same verdict (verified) |
| malloc_block.c | tutorial_solutions/malloc_block.c (no line) | `verifast -c` | verified (3) | - | verified (both) | 2 / 0 / 0 / 0 | same verdict (verified) |
| memcmp.c | tutorial_solutions/memcmp.c (476) | `verifast -c` | verified (14) | - | verified (both) | 1 / 1 / 1 / 2 | same verdict (verified) |
| memcpy.c | tutorial_solutions/memcpy.c (475) | `verifast -c` | verified (20) | - | verified (both) | 3 / 1 / 3 / 0 | same verdict (verified) |
| popn.c | tutorial_solutions/popn.c (446) | `verifast -c -disable_overflow_check` | verified (56) | fails at 55: Potential arithmetic underflow | verified (both) | 1 / 2 / 0 / 0 | same verdict (verified); overflow class: with the check on VeriFast fails at 55, the port states bounds or a wider type |
| push_all.c | tutorial_solutions/push_all.c (451) | `verifast -c -disable_overflow_check` | verified (87) | fails at 98: Potential arithmetic overflow | verified (both) | 0 / 2 / 0 / 2 | same verdict (verified); overflow class: with the check on VeriFast fails at 98, the port states bounds or a wider type |
| reverse.c | tutorial_solutions/reverse.c (452) | `verifast -c -disable_overflow_check` | verified (54) | verified (54) | verified (both) | 2 / 1 / 2 / 1 | same verdict (verified) |
| stack.c | tutorial_solutions/stack.c (443) | `verifast -c -disable_overflow_check` | verified (31) | verified (31) | verified (both) | 2 / 3 / 1 / 1 | same verdict (verified) |
| strlen.c | tutorial_solutions/strlen.c (477) | `verifast -c -disable_overflow_check` | verified (8) | fails at 6: Potential arithmetic overflow | verified (both) | 3 / 2 / 0 / 2 | same verdict (verified); overflow class: with the check on VeriFast fails at 6, the port states bounds or a wider type |
| struct_assignment.c | examples/struct_assignment.c (265) | `verifast -c` | verified (67) | - | verified (both) | 0 / 1 / 0 / 0 | same verdict (verified) |
| sum.c | tutorial_solutions/sum.c (445) | `verifast -c -disable_overflow_check` | verified (52) | fails at 55: Potential arithmetic underflow | verified (both) | 5 / 2 / 0 / 2 | same verdict (verified); overflow class: with the check on VeriFast fails at 55, the port states bounds or a wider type |
| sum_full.c | tutorial_solutions/sum_full.c (449) | `verifast -c -disable_overflow_check` | verified (44) | fails at 73: Potential arithmetic underflow | verified (both) | 0 / 3 / 0 / 3 | same verdict (verified); overflow class: with the check on VeriFast fails at 73, the port states bounds or a wider type |
| swap.c | examples/swap.c (267) | `verifast` | verified (13) | - | verified (both) | 0 / 1 / 0 / 1 | same verdict (verified) |
| swap_main.c | examples/swap.c (267) | `verifast` | verified (13) | - | verified (both) | 1 / 0 / 0 / 0 | same verdict (verified) |

## Twins (87)

Original line = the counterpart, through the line map, of the line cerastes's twin expects.
VeriFast's `at` is the line of its message (often the contract clause consumed), `stmt` the statement it was
executing (the innermost `Executing ...` entry of its `-json` trace); both in the unedited original's numbering
(`+L` = an inserted line, the counterpart of twin line L). VeriFast stops at its first error.

| Twin | cerastes expects (and both modes gave it) | Original line | VeriFast at / stmt | Result |
|---|---|---|---|---|
| account_dispose_leak | leak@32 - yes (c23, c++20) | 29 | 29 / 29 | same verdict, same line |
| byref_drop_keeps_freed_link | permission@101 - yes (c23, c++20) | 85 | 67 / 85 | same verdict, same statement |
| byref_drop_no_free | leak@105 - yes (c23, c++20) | 88 | 88 / 88 | same verdict, same line |
| byref_filter_null_callback | null-dereference@95 - yes (c23, c++20) | 72 | 72 / 72 | same verdict, same line |
| byref_stack_filter_no_fold | permission@114 - yes (c23, c++20) | 102 | 92 / 102 | same verdict, same statement |
| call_in_struct_init_check | check@22 - yes (c23, c++20) | 19 | 19 / 19 | same verdict, same line |
| carrays_vf_fail | out-of-bounds@16, permission@16 - yes (c23, c++20) | 35 | 35 / 35 | same verdict, same line (already in the original (its `~should_fail` function); run without -allow_should_fail) |
| carrays_vf_fail2 | out-of-bounds@16, permission@16 - yes (c23, c++20) | 42 | 42 / 42 | same verdict, same line (already in the original; the first failing function removed, run without -allow_should_fail) |
| cell_leaked | leak@96 - yes (c23, c++20) | 87 | 87 / 86 | same verdict, same line |
| cell_main_check_wrong | check@92 - yes (c23, c++20) | 81 | 81 / 81 | same verdict, same line |
| cell_missing_fold | permission@42 - yes (c23, c++20) | 30 | 25 / 30 | same verdict, same statement |
| cell_swap_nothing | postcondition@68 - yes (c23, c++20) | 58 | 52 / 58 | same verdict, same statement |
| cell_swap_one_side | postcondition@72 - yes (c23, c++20) | 58 | 52 / 58 | same verdict, same statement |
| cell_use_after_dispose | permission@96 - yes (c23, c++20) | +96 | 24 / +96 | same verdict, same statement |
| cell_wrong_ensures_value | postcondition@33 - yes (c23, c++20) | 20 | 14 / 20 | same verdict, same statement |
| deposit_check_wrong | check@55 - yes (c23, c++20) | 53 | 53 / 53 | same verdict, same line |
| functions_index_out_of_list | precondition@169 - yes (c23, c++20) | 196 | 78 / 196 | same verdict, same statement |
| functions_maprec_loses_tail | permission@159 - yes (c23, c++20) | 172 | 30 / 172 | same verdict, same statement |
| global_points_to_syntax_bound | overflow@13 - yes (c23, c++20) | - | not run | no counterpart: the edit removes `<= INT_MAX - 5` bounds the port added for its overflow check; the original has none |
| global_points_to_syntax_check | check@48 - yes (c23, c++20) | 47 | 47 / 47 | same verdict, same line |
| global_points_to_syntax_post | postcondition@26 - yes (c23, c++20) | 24 | 15 / 24 | same verdict, same statement |
| globals_check | check@20 - yes (c23, c++20) | 26 | 26 / 26 | same verdict, same line |
| globals_post | postcondition@15 - yes (c23, c++20) | 18 | 13 / 18 | same verdict, same statement |
| globals_unowned_call | permission@19 - yes (c23, c++20) | +19 | 12 / +19 | same verdict, same statement |
| globals_heap_leak | leak@39 - yes (c23, c++20) | 38 | 38 / 37 | same verdict, same line |
| globals_struct_unowned | permission@21 - yes (c23, c++20) | 17 | 17 / 17 | same verdict, same line (only the dropped ownership of ctr->f; the twin also drops x) |
| issue310_post | postcondition@19 - yes (c23, c++20) | 13 | 7 / 13 | same verdict, same statement |
| malloc_block_free_local | invalid-free@18 - yes (c23, c++20) | +18 | +18 / +18 | same verdict, same line |
| malloc_block_read_first | uninitialized@15 - yes (c23, c++20) | +15 | +15 / +15 | same verdict, same line |
| memcmp_ensures_not_one | postcondition@43 - yes (c23, c++20) | 22 | 3 / 22 | same verdict, same statement |
| memcmp_equal_no_compare | postcondition@19 - yes (c23, c++20) | - | not run | no counterpart: the edit is in a pure helper that stands for the original's built-in sequence equality |
| memcmp_equal_wider_call | overflow@21, permission@21, postcondition@21 - yes (c23, c++20) | - | not run | no counterpart: the edit is in a pure helper that stands for the original's built-in sequence equality |
| memcmp_invariant_no_result | postcondition@43 - yes (c23, c++20) | 22 | 8 / 13 | loop contract (VeriFast's requires/ensures) against loop invariant: cerastes fails the function's postcondition, VeriFast the loop's `ensures` |
| memcmp_vacuity | check@43 - yes (c23, c++20) | +43 | +43 / +43 | same verdict, same line |
| memcpy1_body_wrong_value | invariant-preserved@33 - yes (c23, c++20) | 23 | 24 / 22 | loop contract against invariant: as memcpy_body_wrong_value (24 against 23) |
| memcpy_body_wrong_value | invariant-preserved@18 - yes (c23, c++20) | 6 | 7 / 5 | loop contract against invariant: same loop, VeriFast fails its `ensures` (7), cerastes invariant-preserved at the invariant (counterpart: `requires`, 6) |
| memcpy_ensures_no_forall | check@48 - yes (c23, c++20) | 42 | 42 / 42 | same verdict, same line |
| memcpy_test_null_zero_count | permission@47 - yes (c23, c++20) | +47 | verified | VERDICT DIFFERS: VeriFast verifies `memcpy(0, 0, 0)`; cerastes's range atoms need a non-null pointer into a live block (the port's header, item 3) |
| memcpy_test_short_dest | permission@47 - yes (c23, c++20) | 41 | 2 / 41 | same verdict, same statement |
| memcpy_test_vacuity | check@49 - yes (c23, c++20) | +49 | +49 / +49 | same verdict, same line |
| memcpy_test_wrong_value | check@48 - yes (c23, c++20) | 42 | 42 / 42 | same verdict, same line |
| popn_invariant_without_instance | permission@138 - yes (c23, c++20) | 107 | 86 / 107 | same verdict, same statement |
| popn_n_above_count | precondition@165 - yes (c23, c++20) | +165 | 100 / +165 | same verdict, same statement |
| popn_vacuous_end | check@141 - yes (c23, c++20) | +141 | +141 / +141 | same verdict, same line |
| push_all_get_count_wrong_result | postcondition@76 - yes (c23, c++20) | 104 | 85 / 104 | same verdict, same statement |
| push_all_no_bound | fold@106, fold@106 - yes (c23, c++20) | - | not run | no counterpart: the edit removes or changes a bound cerastes's port added (the count is a C int here, a mathematical integer in VeriFast) |
| push_all_no_keeps | leak@74, permission@75 - yes (c23, c++20) | - | not run | no counterpart: CERASTES_KEEPS has no counterpart: the original uses lemmas over lseg |
| push_all_wrong_count | postcondition@111 - yes (c23, c++20) | 157 | 126 / 157 | same verdict, same statement |
| reverse_dispose_nonempty | check@121 - yes (c23, c++20) | 153 | 155 / 155 | the port's own `check(head == NULL)` before its `abort` stands for VeriFast's leak report at the end of the function |
| reverse_invariant_swapped | invariant-preserved@100 - yes (c23, c++20) | 132 | 132 / 141 | same verdict, same line |
| reverse_main_wrong_check | check@134 - yes (c23, c++20) | 165 | 165 / 165 | same verdict, same line |
| reverse_measure_grows | termination@101 - yes (c23, c++20) | - | not run | no counterpart: VeriFast's original states no measure: termination is not checked there |
| reverse_not_reversed | postcondition@113 - yes (c23, c++20) | 146 | 124 / 146 | same verdict, same statement |
| reverse_push_wrong_value | postcondition@70 - yes (c23, c++20) | 66 | 35 / 64 | predicate value parameter (question 548): VeriFast fails the `close nodes(n, ints_cons(value, values))`, cerastes, whose predicate has no value, the postcondition |
| stack_dispose_nonempty | check@95 - yes (c23, c++20) | 67 | 69 / 69 | as reverse_dispose_nonempty |
| stack_pop_empty | null-dereference@82 - yes (c23, c++20) | 55 | 55 / 55 | same verdict, same line |
| stack_pop_leaked_node | leak@86 - yes (c23, c++20) | 60 | 60 / 59 | same verdict, same line |
| stack_pop_wrong_count | postcondition@86 - yes (c23, c++20) | 59 | 50 / 59 | same verdict, same statement |
| stack_push_missing_fold | permission@71 - yes (c23, c++20) | 45 | 18 / 45 | same verdict, same statement |
| stack_push_no_bound | overflow@62, fold@72 - yes (c23, c++20) | - | not run | no counterpart: the edit removes or changes a bound cerastes's port added (the count is a C int here, a mathematical integer in VeriFast) |
| stack_use_after_dispose | permission@110 - yes (c23, c++20) | +110 | 49 / +110 | same verdict, same statement |
| strlen_bound_dropped | overflow@17 - yes (c23, c++20) | 6 | 6 / 6 | same verdict, same line (the original has no bound: it is the original with the overflow check on) |
| strlen_ensures_no_sign | conversion@12 - yes (c23, c++20) | - | not run | no counterpart: the edit drops `0 <= r` before the cast `(size_t)r`, a clause the port added |
| strlen_ensures_off_by_one | postcondition@22 - yes (c23, c++20) | 15 | 3 / 15 | same verdict, same statement |
| strlen_invariant_strict | invariant-entry@16, invariant-preserved@16 - yes (c23, c++20) | - | not run | no counterpart: the original's loop contract states no bound of i |
| strlen_main_no_terminator | out-of-bounds@28 - yes (c23, c++20) | +28 | 2 / +28 | same verdict, same statement |
| strlen_main_vacuity | check@29 - yes (c23, c++20) | +29 | +29 / +29 | same verdict, same line |
| strlen_main_wrong_length | check@28 - yes (c23, c++20) | 23 | 23 / 23 | same verdict, same line |
| struct_assignment_precondition | precondition@22 - yes (c23, c++20) | 112 | 104 / 112 | same verdict, same statement |
| sum_bound_off_by_one | postcondition@86 - yes (c23, c++20) | - | not run | no counterpart: the bound of the result is a clause the port added for its overflow check |
| sum_dispose_leak_null_instance | leak@144 - yes (c23, c++20) | 115 | 115 / 115 | same verdict, same line |
| sum_get_sum_no_fold | permission@96 - yes (c23, c++20) | 68 | 63 / 68 | same verdict, same statement |
| sum_int_accumulator_overflow | overflow@82 - yes (c23, c++20) | 55 | 55 / 55 | same verdict, same line (the original's result is `int` already: it is the original with the overflow check on) |
| sum_is_empty_inverted | postcondition@69 - yes (c23, c++20) | 44 | 36 / 44 | same verdict, same statement |
| sum_recursion_same_argument | termination@80 - yes (c23, c++20) | - | not run | no counterpart: VeriFast's original states no measure: termination is not checked there |
| sum_vacuous_after_recursive_call | check@84 - yes (c23, c++20) | +84 | +84 / +84 | same verdict, same line |
| sum_vacuous_dispose_end | check@145 - yes (c23, c++20) | +145 | +145 / +145 | same verdict, same line |
| sum_vacuous_get_sum | check@86 - yes (c23, c++20) | +86 | +86 / +86 | same verdict, same line |
| sum_full_get_sum_wrong_add | postcondition@77 - yes (c23, c++20) | 76 | 67 / 76 | same verdict, same statement |
| sum_full_main_missing_pop | precondition@147 - yes (c23, c++20) | 139 | 118 / 139 | same verdict, same statement |
| sum_full_main_no_steps | check@140 - yes (c23, c++20) | - | not run | no counterpart: the two written steps are the port's own (VeriFast evaluates the fixpoint itself) |
| sum_full_main_third_pop | precondition@147 - yes (c23, c++20) | +147 | 104 / +147 | same verdict, same statement |
| sum_full_push_no_bound | fold@103 - yes (c23, c++20) | - | not run | no counterpart: the edit removes or changes a bound cerastes's port added (the count is a C int here, a mathematical integer in VeriFast) |
| sum_full_seq_sum_no_len_guard | overflow@61 - yes (c23, c++20) | - | not run | no counterpart: the edit is in the guard that only the port's `long long` sum function has |
| swap_vf_alias | permission@28 - yes (c23, c++20) | - | not run | no counterpart: the edited caller `use_swap` is not in the original |
| swap_vf_point_alias | permission@25 - yes (c23, c++20) | 22 | 5 / 22 | same verdict, same statement |
| swap_main_leak | leak@40 - yes (c23, c++20) | 38 | 38 / 37 | same verdict, same line |

## Line maps

Checked by script against the originals (linemaps.py exact text, linemaps_sim.py low similarity, read by eye,
linemaps_align.py alignment). Four were wrong and are repaired (comment lines only):

- carrays.c: every entry's port line was one short (10:1 for 11:1, ... 42:26 for 43:26).
- malloc_block.c: every entry wrong; now 10:3, 14:7, 16:11, 17:12, 18:13, 19:15.
- call_in_struct_init.c: three entries named port line 5 (a header comment); now 16:8, 22:14, 25:19.
- struct_assignment.c: 5:11 is 20:11; 39:33, 42:36, 48:42, 51:45 were one past, 64:59 and 76:74 off; now 39:32, 42:35, 48:41, 51:44, 64:60, 76:72.

The other 22 hold: an entry whose two texts differ is a paraphrase (contract, predicate, cast, `NULL`,
`CHECK`), or a split line (memcmp.c 39:16). The maps of the two carrays_vf_fail twins are right.

## Limits of this comparison

- VeriFast reports one error and stops; where a twin expects more than one, only one is compared.
- The twins' counterpart edits are written by hand in vf_twins.py (SPEC); `twin-<name>/` under lane-v/run/ holds each edited original.
- functions.c's twins ran on the copy with the five ghost names renamed (not an unmodified original).
- cell.c's and functions.c's twins ran with `-disable_overflow_check` (no testsuite line).
- Categories are not compared (VeriFast has none).

Totals: same line 33, same statement 32, differs 7, no counterpart 15.
Twins whose cerastes run was not as expected: none
