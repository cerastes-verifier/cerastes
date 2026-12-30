# Lane A: pairs (M4.8 session 1)

## 1. The `twin-exempt` files (86 marked at the start)

| File (under tests/) | Verdict | Reason |
|---|---|---|
| annotations/header/cerastes_h.c | holds | header coverage; its rules fail in annotations/negative (c_invariant_on_null, c_requires_on_statement and others name contracts/c_mode.c) |
| annotations/header/cerastes_h.cpp | STALE MARKER REMOVED | negative/undef_cerastes_in_source.cpp already names it |
| annotations/macros/system_header_redefinition.cpp | holds | the failing cases report in a header; SystemHeaderMacroTests (scripts/test_run_tests.py) has them |
| annotations/regressions/adl_old_in_template.cpp | holds | false-positive control; the rejection it guards is pinned by annotations/negative/old_* |
| annotations/regressions/shadow_checks_not_other_names.cpp | STALE MARKER REMOVED | 8 negative/invariant_shadowed_* and contract_hides_member_* already name it |
| annotations/regressions/user_forall_in_template.cpp | holds | false-positive control; the rejection (spec_call_in_code) is pinned by annotations/negative/constant_context_* and others |
| annotations/regressions/user_old_in_check.cpp | holds | false-positive control; cerastes::old in a check is rejected by negative/old_in_check*.cpp |
| annotations/regressions/user_old_in_requires.cpp | holds | false-positive control; cerastes::old in a requires is rejected by negative/old_in_requires.cpp |
| annotations/seq_range_kept_by_operations.c | holds | no C program can violate the implied requires; the three viper-smoke s60_a_*_fail.vpr twins exist |
| annotations/seq_wf_application_range.c | holds | as above; the three viper-smoke twins exist |
| annotations/source_macro_for_name_outside_ascii.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| annotations/source_names_outside_ascii.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| annotations/source_raw_string_after_string.cpp | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| annotations/source_raw_string_holding_splice.cpp | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| memory/array_rows_guarded_atoms.c | holds | control of a rejection pin (array_rows_reject_guarded_atoms.c); states atoms only |
| memory/array_rows_struct_elem_marker_controls.c | holds | control of array_rows_struct_elem_reject_markers.c; the range markers fail in range_marker_must_init_partial.c and range_struct_marker_unwritten.c |
| memory/fnptr_pred_clause_fn_unread.c | holds | nothing applies the predicate: no row; 6 rejected fnptr_pred_clause_fn_unread_* are the other side |
| memory/fnptr_pred_clause_fn_unread_getter.c | holds | the same for a getter that nothing applies: no row |
| memory/heap_array_loop_struct_part_maybe_null_order.c | TWIN WRITTEN | negative/heap_array_loop_struct_part_maybe_null_order_false_check.c: the other order is its own lowering branch; only a must-fail shows that branch states nothing false |
| memory/heap_loop_param_atoms.c | holds | pin of cost (no outcome changes); heap_loop_param_block.c has the error twin heap_loop_param_block_freed.c, and a long twin of this one exists (does not count for a short positive) |
| memory/init_uncalled.c | holds | bodyless trusted contract, nothing to fail; 3 rejected reject_marker_uncalled_* name it |
| memory/marked_field_strict_alias_store.c | holds | documented blind spot of --strict-init: acceptance is the pin; the failing form is the rejected direct store |
| memory/marked_field_strict_callee_store.c | holds | the same, through a callee |
| memory/matrix_member_global_address.c | holds | only forms an address; the rejected pin matrix_member_global_address_init_c.c names it |
| memory/matrix_member_global_address_init.cpp | holds | the C++ reading of a rejected C text; only forms an address |
| memory/not_invalidating_typedef_unused.c | holds | inert declaration; rejected pin reject_not_invalidating_typedef_used.c names it |
| memory/own_via_cond_unfold_only.c | TWIN WRITTEN | negative/own_via_cond_unfold_only_wrong.c: no own_via_cond_* twin takes the unfold-only route (every one that unfolds also writes a fold) |
| memory/own_walk_block_site_contract_list.c | TWIN WRITTEN | negative/own_walk_block_site_contract_list_handed_away.c: the list form of the contract had no must-fail; the block-site twins are another contract shape |
| memory/owning_field_loop_owning_local_free_empty.c | holds | calloc leaves the field NULL, so dropping free(v->data) is not a leak; owning_field_loop_owning_local_free_leak.c is the failing form |
| memory/pack_system_header_pack.c | holds | gate (#pragma pack of a system header is no pragma of the program); pack_reject_macro.c is the refused side |
| memory/pred_unread_predicate.c | holds | an unread predicate is not checked; the read forms are the pins pred_reject_* |
| memory/static_header_own_macro_argument.c | holds | gate; 2 rejected static_header_* name it |
| scalar/attr_allowed_ok.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by attr_* (16) |
| scalar/attr_allowed_ok_cpp.cpp | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by attr_* (16) |
| scalar/config_define_in_macro_argument.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by config_read_* (63) |
| scalar/config_define_operand.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by config_read_* (63) |
| scalar/config_define_operand_digraph.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by config_read_* (63) |
| scalar/config_names_in_comments_and_strings.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by config_read_* (63) |
| scalar/config_no_paste_one_letter_names.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by config_read_* (63) |
| scalar/config_own_macro_defined.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by config_read_* (63) |
| scalar/config_own_macro_ifdef.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by config_read_* (63) |
| scalar/pragma_diagnostic_ok.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by pragma_* (12) |
| scalar/pragma_diagnostic_word_macro_ok.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by pragma_* (12) |
| scalar/pragma_gcc_diagnostic_push_pop.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by pragma_* (12) |
| scalar/pragma_skipped_group_ok.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by pragma_* (12) |
| scalar/pragma_skipped_other_ok.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by pragma_* (12) |
| scalar/source_assert_over_lines.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_comma_paste_in_argument.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_comma_paste_* (6) |
| scalar/source_comma_paste_unused.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_comma_paste_* (6) |
| scalar/source_comma_paste_uses.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_comma_paste_* (6) |
| scalar/source_command_line_literal_outside_ascii.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_comment_before_directive.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_computed_include_quoted.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_crlf_line_ends.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_defined_alternative_tokens.cpp | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_defined_* (11) |
| scalar/source_defined_grouped.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_defined_* (11) |
| scalar/source_defined_iso646.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_defined_* (11) |
| scalar/source_defined_paster.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_defined_* (11) |
| scalar/source_defined_string_macro.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_defined_* (11) |
| scalar/source_digit_separator_closed_in_skipped_group.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_elifndef_skipped_group.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_include_comment_closed.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_include_forward_slash_skipped_group.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_include_next_lookalikes.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_largest_integer_in_if.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_percent_operator.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_plain_char_constant_in_if.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_predicate_names_outside_conditions.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_push_macro_plain_literal.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_stringize_operator.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_strings_outside_conditions.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/source_system_condition_macro.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_system_condition_* / source_* paste (6) |
| scalar/source_system_paste_in_condition.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_system_condition_* / source_* paste (6) |
| scalar/source_warning_comment_closed.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by source_* |
| scalar/static_assert_pure_body.c | holds | a pure function nothing calls is not read; the only error would be the exempt assertion, which nothing reports |
| scalar/sysroute_twice_quoted.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by sysroute_twice.c |
| scalar/warn_accepted_neighbours.c | holds | front-end gate, no emitted row: the failing form is a rejection, pinned by reject_warn_* (186) |
| vlibc/exception_spec_same.cpp | holds | vlibc is no twin area; gate: the other specification is rejected (5 negative/exception_spec_*) |
| vlibc/header_name_guarded_header.c | holds | vlibc is no twin area; gate on header names: its refusals are pinned (negative/header_name_*, 60) |
| vlibc/header_name_in_cerastes_group.c | holds | vlibc is no twin area; gate on header names: its refusals are pinned (negative/header_name_*, 60) |
| vlibc/header_name_in_cplusplus_group.cpp | holds | vlibc is no twin area; gate on header names: its refusals are pinned (negative/header_name_*, 60) |
| vlibc/header_name_member_of_namespace.cpp | holds | vlibc is no twin area; gate: refusals pinned (11 negative/header_name_namespace_*) |
| vlibc/header_name_namespace_after_include.cpp | holds | vlibc is no twin area; gate: refusals pinned (11 negative/header_name_namespace_*) |
| vlibc/header_name_quoted_opens.c | holds | vlibc is no twin area; gate on header names: its refusals are pinned (negative/header_name_*, 60) |
| vlibc/header_name_vlibc_cstdlib_own_guard.cpp | holds | vlibc is no twin area; gate on header names: its refusals are pinned (negative/header_name_*, 60) |
| vlibc/header_name_vlibc_string_brings_cerastes.c | holds | vlibc is no twin area; gate on header names: its refusals are pinned (negative/header_name_*, 60) |

Count: 86 = 81 holds, 2 STALE MARKER REMOVED, 3 TWIN WRITTEN

## 2. The gaps the notes name (each: the pair that exists, or a new pair). All new files run in both modes on the frozen base (clang4 lane `tmv2-final`, 145 runs as their headers; the two `.cpp` locally)

### `m4.8.md` l. 9, Part E's shapes

| Shape | Pair |
|---|---|
| designated lists for a matrix member | NEW `matrix_member_designated_init.c` + `negative/matrix_member_designated_init_wrong.c` (array designators `[i] =` stay refused: `negative/matrix_reject_init_c.c`, `struct_array_reject_designators.c`) |
| matrices of enumerations | NEW `matrix_enum_bool.c` + `negative/matrix_enum_bool_wrong.c` (2D local and global); `negative/matrix_depth3_cells_enum_wrong.c`, `negative/matrix_depth3_member_cells_enum_wrong.c` (their positives existed with no enum twin) |
| matrices of `bool` | NEW twins: `matrix_enum_bool_wrong.c` (2D local), `matrix_enum_bool_global_bool_wrong.c` (global); depth 3 member had one (`matrix_depth3_member_cells_wrong.c`) |
| matrices of pointers | existing: `matrix_cells.c`/`_wrong`, `matrix_depth3_cells.c`/`_wrong`, `matrix_global_ptr.cpp`, `matrix_value_copy_ptr.c`, `matrix_depth3_member_pointer.c` with their twins |
| depth-3 members | existing: `matrix_depth3_member*.c` with their `negative/*_wrong` twins |

### `m4.8.md` l. 26, audit A3's sixteen rows (probes of `internal/pending/m4.5e1e2e/audit-probes`; expect lines are A3's measured rows)

All `array_rows_param_depth3_<name>.c` + `negative/..._wrong.c`: ghosts per cell = `clause_cells`; `cerastes_old`/`decreases` = `old_decreases`; counts of zero and below = `counts`, `zero_count`; forwarder pairings and two `reads` = `forward`; pairing at a return = `pairing_return`; amounts = `amounts`; index outside in an invariant = `inv_index`; loops with callees, other forms, same leaf = `loop_callee`, `loop_forms`, `same_leaf`; sequencing beside an access, forwarded, guarded = `seq_access`, `seq_forward`, `seq_guarded`; sequenced forms = `sequenced`, `and_chain`, `conditional`; `bool` cells = `bool_cells`; beside other atoms = `beside_forall`, `beside_heap`; C++ = `cxx` (`.cpp`); bounds of 1 = `ones`.
HELD: the struct range beside (`lane-a/held/array_rows_param_depth3_beside_struct{,_wrong}.c`): verifies and fails as expected, but `lint_viper.py` refuses its (correct) Viper (4 rows: no type witness entry names `p_a__0` in `f_both__0__wf`), so it would turn `check.sh` red.

### `m4.8.md` l. 535, Audit J's three probe sets (M4.7 s7)

NEW `own_list_nodes_byref_return` (+ `negative/_freed`, `_lost`), `..._break` (+ `_twice`, `_lost`), `..._cell_loop` (+ `_freed`, `_lost`); `j.h` inlined without `static inline`, `st`/`tn` dropped. 19 to 50 s a run.

### `m4.8.md` l. 543, a dispatcher with a heap block in its result

The row itself has a pair already: `fnptr_ct_result_values.c` + `negative/fnptr_ct_result_values_unwritten.c` (`function-type:uninitialized`). Question 824's refusal for a function type WITH an implementer had none: NEW `static_local_ext_dispatcher_block_stays.c`, `negative/static_local_ext_dispatcher_block_stays_wrong.c`, `negative/static_local_ext_dispatcher_block_result.c` (rejected).

## 3. Question 1020's two untested failure paths
`lane-a/selftest_1020_patch.py` (3 tests, OK on the frozen base by `selftest_1020_run.py`): the reading's child killed (exit 3, directory removed); SIGINT and SIGTERM to the driver; the twin without the FIFO. The 300 s limit was run once (`lane-a/sig/wait.log`: `did not finish within 300 seconds`, exit 3); a cheap test needs a driver hook (report).

## 4. Pins of 2209
| Pin | Negative | Positive | Note |
|---|---|---|---|
| F21 | `negative/forall_element_fact_ensures_false_alarm.c` (3 `division-by-zero`) | `forall_element_fact_returned.c` | |
| F22 | `negative/global_struct_array_tentative_zeros.c` (`invariant-entry`) | `global_struct_array_static_zeros.c` | NOT a defect: record 0041 item 3 (a tentative definition's value is unknown); scalars too |
| R10 | `negative/matrix_member_cell_initializer_c.c` (`unsupported_type`, c23) | `matrix_member_cell_assigned.c` + `negative/matrix_member_cell_assigned_wrong.c` | C++ accepts the initializer |
| F18's four shapes | OWED to M4.8's last session (wait for S20) | | |

## Expect lines changed after a first run (all new files)
- `array_rows_param_depth3_forward_wrong.c`: A3 measured two rows at `bad_fw_reads_two_to_owns` (needs-to-own, then may-be-one-object); the base reports the first only (the second is emitted, masked after the first): one expect removed, lines renumbered.
- Probe text changed (not the rows): `forward` (the `g_*_rr` helpers no longer add, A3's unbounded sums overflowed); `[[maybe_unused]]` on unused parameters of positives; `pairing_return` positive lost `(void)a` (refused: a row pointer used as a value); negatives that call an `ok_` function carry it; the `matrix_*` new files gained reads of their variables (warnings) and two errors that masked each other were split into two files; `static_local_ext_dispatcher_block_stays*` `where` reworked (warning).
