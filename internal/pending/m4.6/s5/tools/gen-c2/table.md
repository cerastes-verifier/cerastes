| file (N/ = negative/) | modes | expect | 0075 | rule pinned | U |
|---|---|---|---|---|---|
| const_array_table.c | both | verified | 11 | E-sites: read at a variable index; holder group; program_start rows |  |
| N/const_array_table_claim_wrong.c | both | error postcondition @ L14 | 11 | value rows at a variable index |  |
| N/const_array_table_loose_wrong.c | both | error out-of-bounds @ L14 | 11 | bound row of a read of K | U |
| N/const_array_table_vacuity.c | both | error check @ L22 | 11 | program_start vacuity (RO2) |  |
| const_array_global_int.c | both | verified | 11 | read at variable and constant index; holder; loop carries the group; sizeof |  |
| N/const_array_global_int_loop_wrong.c | both | error invariant-preserved @ L21 | 11 | loop group invariants / holder's ensures |  |
| N/const_array_global_int_wrong_const.c | both | error check @ L21 | 11 | rule E (C) / value row (C++) |  |
| N/const_array_global_int_wrong_sizeof.c | both | error check @ L20 | 11 | sizeof |  |
| const_array_global_zero_rest.c | both | verified | 11 | zero-rest quantifier row of the group; rule E's zero |  |
| N/const_array_global_zero_rest_wrong.c | both | error postcondition @ L14 | 11 | the rest quantifier starts at n (off-by-one twin) |  |
| N/const_array_global_zero_rest_wrong_value.c | both | error check @ L20 | 11 | rule E's zero rest / the rest row |  |
| const_array_global_chars.c | both | verified | 11 | value rows at the cell types' ranges | U |
| N/const_array_global_chars_wrong_signed.c | both | error check @ L24 | 11 | negative cell value |  |
| N/const_array_global_chars_wrong_high.c | both | error check @ L24 | 11 | byte >= 128 of a string initializer |  |
| N/const_array_global_chars_wrong_pick.c | both | error postcondition @ L14 | 11 | value row of a cell (U[0] == 200 and U[3] == 7 each violate) |  |
| const_array_global_wide.c | both | verified | 11 | value rows at each integer width; rule E for each | U |
| N/const_array_global_wide_wrong.c | both | error check @ L19 | 11 | the widest value row |  |
| const_array_global_list_forms.c | both | verified | 11 | the initializer's cells (one source Global::elems) |  |
| N/const_array_global_list_forms_wrong.c | both | error check @ L18 | 11 | enumerator fold in a list |  |
| const_array_global_string.c | both | verified | 11 | string argument over K (str_fz, the lend at /2); the string initializer's cells and zero rest |  |
| N/const_array_global_string_wrong_len.c | both | error postcondition @ L26 | 11 | str_fz over a read-only block |  |
| N/const_array_global_string_wrong_rest.c | both | error check @ L34 | 11 | string initializer's zero rest |  |
| N/const_array_global_string_wrong_byte.c | both | error check @ L33 | 11 | string initializer's bytes |  |
| const_array_global_string_macro.c | both | verified | 11 | the written-literal predicate at a const array initializer |  |
| N/const_array_global_string_macro_wrong.c | both | error postcondition @ L27 | 11 |  |  |
| const_array_global_exact_fit.c | C | verified | 11 | string initializer exactly filling the array (no terminator) |  |
| N/const_array_global_exact_fit_strlen.c | C | error out-of-bounds @ L26 | 11 | str_fz precondition over K (application.precondition) | U |
| const_array_static_local.c | both | verified | 11 | static local read-only block per function (owner), no implicit owns atom |  |
| N/const_array_static_local_wrong.c | both | error postcondition @ L21 | 11 | distinct blocks per static local |  |
| const_array_static_local_recursive.c | both | verified | 11 | holder in a recursive call cycle; the group re-inhaled after the call |  |
| N/const_array_static_local_recursive_wrong.c | both | error postcondition @ L16; error postcondition @ L19 | 11 | recursive holder's ensures |  |
| const_array_static_local_string.c | both | verified | 11 | string argument over a static local K |  |
| N/const_array_static_local_string_wrong.c | both | error postcondition @ L25 | 11 |  |  |
| const_array_chain.c | both | verified | 9 and 11 | holders by call edges; group in requires/ensures byte for byte |  |
| N/const_array_chain_wrong_len.c | both | error check @ L26 | 9 and 11 | str_fz over K in a holder |  |
| N/const_array_chain_wrong_byte.c | both | error postcondition @ L28 | 9 and 11 | value row read through a callee |  |
| N/const_array_chain_vacuity.c | both | error check @ L43 | 9 and 11 | vacuity of holders' group rows |  |
| const_array_never_called.c | both | verified | 9 and 11 | a holder with no caller |  |
| N/const_array_never_called_wrong.c | both | error postcondition @ L14 | 9 and 11 |  |  |
| const_array_no_main.c | both | verified | 9 and 11 | no entry: holders only | U |
| N/const_array_no_main_wrong.c | both | error postcondition @ L14 | 9 and 11 |  |  |
| const_array_shared_callers.c | both | verified | 9 and 11 | the group exhaled and re-inhaled by each call |  |
| N/const_array_shared_callers_wrong.c | both | error check @ L27 | 9 and 11 |  |  |
| const_array_loop_calls_holder.c | both | verified | 9 and 11 | loop carry through an expr_touches call of a holder (the loop must carry the group) |  |
| N/const_array_loop_calls_holder_wrong.c | both | error invariant-preserved @ L21 | 9 and 11 |  |  |
| const_array_two_blocks.c | both | verified | 11 | two unique GB_ blocks; both groups in one holder |  |
| N/const_array_two_blocks_wrong.c | both | error check @ L21 | 11 |  |  |
| const_array_beside_literal.c | both | verified | 9 and 11 | program_start: write/2 of K beside a literal group (aliasing) |  |
| N/const_array_beside_literal_wrong.c | both | error postcondition @ L28 | 9 and 11 |  |  |
| N/const_array_beside_literal_vacuity.c | both | error check @ L35 | 9 and 11 | aliasing: the write/2 + write/(L+1) sum must stay satisfiable |  |
| const_array_beside_mutable.c | both | verified | 9 and 11 | main's loop: array place + read-only group side by side | U |
| N/const_array_beside_mutable_wrong.c | both | error check @ L21 | 9 and 11 |  |  |
| const_array_contract.c | both | verified | 11 | contract read framing (__wf framing disjunct + pre/post tie); invariant read of K | U |
| N/const_array_contract_wrong_ensures.c | both | error postcondition @ L14 | 11 | contract read: the ensures value |  |
| N/const_array_contract_unbounded.c | both | error out-of-bounds @ L11 | 11 | the __wf framing disjunct's bound (the new out-of-bounds row of part-c2-vir 2.8) | U |
| N/const_array_contract_invariant_wrong.c | both | error invariant-entry @ L21 | 11 | loop invariant reads K (inv_elem carried) | U |
| const_array_holder_loop.c | both | verified | 11 | a holder's loop carries the group (RO3) |  |
| N/const_array_holder_loop_wrong.c | both | error invariant-preserved @ L15 | 11 |  |  |
| const_array_range_arg.c | both | verified | 11 | decay of K as a range argument; the lend; the callee's ensures reads the values |  |
| N/const_array_range_arg_wrong.c | both | error postcondition @ L20 | 11 | offset range: values from the cells |  |
| N/const_array_range_arg_past.c | both | error permission @ L19 | 11 | range rows: offset + count <= len (off-by-one twin) |  |
| N/const_array_range_arg_offset_past.c | both | error permission @ L19 | 11 | range rows with an offset | U |
| const_array_two_sites.c | both | verified | 11 | lend divisors N+1 for overlapping sites of one root (the /3 and /4 rows) |  |
| N/const_array_two_sites_wrong.c | both | error postcondition @ L20 | 11 |  |  |
| const_array_string_arg.c | both | verified | 6 | string argument at offset 0 and at an offset (str_fz over K) |  |
| N/const_array_string_arg_wrong.c | both | error postcondition @ L26 | 6 | offset of the string root |  |
| N/const_array_string_arg_lend_conflict.c | both | error permission @ L40 | 11 | RO6: the lend/hold row (assert false with its own map entry) | U |
| N/const_array_range_arg_lend_conflict.c | both | error permission @ L25 | 11 | RO6 for a range site | U |
| const_array_pointer_local_string.c | both | verified | 6 | K2 (c): a pointer local's initializer; the tie |  |
| N/const_array_pointer_local_string_wrong.c | both | error postcondition @ L27 | 6 |  |  |
| const_array_pointer_local_read.c | both | verified | 6 | a read through a pointer local tied to K (K2 (c)) | U |
| N/const_array_pointer_local_read_wrong.c | both | error postcondition @ L15 | 6 |  |  |
| const_array_fold.c | both | verified | 11 | rule E for each array kind; the zero rest literal |  |
| N/const_array_fold_wrong_global.c | both | error postcondition @ L13 | 11 | rule E: the literal is the cell's value (global) |  |
| N/const_array_fold_wrong_static.c | both | error postcondition @ L12 | 11 | rule E: static local |  |
| N/const_array_fold_wrong_local.c | both | error postcondition @ L12 | 11 | rule E: local const_cells |  |
| N/const_array_fold_wrong_rest.c | both | error postcondition @ L13 | 11 | rule E: zero rest |  |
| const_array_local.c | both | verified | 11 | a local const array is an ordinary local array (no read-only block) |  |
| N/const_array_local_wrong.c | both | error check @ L13 | 11 |  |  |
| const_array_local_index.c | both | verified | 11 | local const array at a variable index |  |
| N/const_array_local_index_wrong.c | both | error out-of-bounds @ L13 | 11 | off-by-one bound of a local const array |  |
| const_array_local_dynamic.c | both | verified | 11 | local const array with a dynamic list (no const_cells: T-FOLD never applies) |  |
| N/const_array_local_dynamic_wrong.c | both | error postcondition @ L13 | 11 |  |  |
| const_array_local_range.c | both | verified | 11 | local const array decays like any local array |  |
| N/const_array_local_range_wrong.c | both | error check @ L25 | 11 |  |  |
| const_array_long_64.c | both | verified | 11 | one value row per element at scale |  |
| N/const_array_long_64_wrong.c | both | error check @ L20 | 11 | the last value row |  |
| const_array_sizeof.c | both | verified | 11 | sizeof of a read-only block |  |
| N/const_array_sizeof_wrong.c | both | error postcondition @ L13 | 11 |  |  |
| const_array_static_local_main.c | both | verified | 11 | the entry holds its own static const local |  |
| N/const_array_static_local_main_wrong.c | both | error invariant-preserved @ L13 | 11 |  |  |
| const_array_constexpr.cpp | C++ | verified | 11 | D2: constexpr arrays; rule E in constant contexts | U |
| N/const_array_constexpr_wrong.cpp | C++ | error check @ L24 | 11 | rule E in C++ | U |
| const_array_constexpr_string.cpp | C++ | verified | 11 | D2: constexpr string array as a string argument | U |
| N/const_array_constexpr_string_wrong.cpp | C++ | error postcondition @ L26 | 11 |  |  |
| const_array_global_declared.c | both | verified | 11 | the lifted L11 row: a const global array declaration |  |
| N/const_array_global_declared_wrong.c | both | error postcondition @ L13 | 11 |  |  |
| N/const_array_global_no_terminator.c | both | error out-of-bounds @ L25 | 11 | str_fz precondition over K (application.precondition) |  |
| N/const_array_reject_bool.c | both | rejected cerastes-unsupported_type @ L9; warn #177 @ L9 | 11 | const_array_gate row 6 (bool) |  |
| N/const_array_reject_enum.c | both | rejected cerastes-unsupported_type @ L10; warn #177 @ L10 | 11 | const_array_gate row 6 (enumeration) |  |
| N/const_array_reject_struct_elem.c | both | rejected cerastes-unsupported_type @ L12; warn #177 @ L12 | 11 | const_array_gate row 4 |  |
| N/const_array_reject_pointer_elem.c | both | rejected cerastes-unsupported_type @ L9; warn #177 @ L9 | 11 | const_array_gate row 5 |  |
| N/const_array_reject_matrix.c | both | rejected cerastes-unsupported_type @ L9; warn #177 @ L9 | 11 | const_array_gate row 3 |  |
| N/const_array_reject_typedef.c | both | rejected cerastes-unsupported_declaration @ L10; rejected cerastes-unsupported_type @ L11; warn #177 @ L11 | 11 | const_array_gate row 1; array_type_reason | U |
| N/const_array_reject_no_initializer.c | C | rejected cerastes-unsupported_declaration @ L10; warn #177 @ L10 | 11 | const_array_gate row 7 | U |
| N/const_array_reject_volatile.c | C | rejected cerastes-unsupported_type @ L8 | 11 | const_array_gate row 0 (volatile) with const | U |
| N/const_array_reject_address_of.c | both | rejected cerastes-unsupported_expression @ L12 | 11 | 5.1: &K (new S15 text) |  |
| N/const_array_reject_owns_atom.c | both | rejected cerastes-unsupported_annotation @ L11 | 11 | 5.1 row A (K4) |  |
| N/const_array_reject_reads_atom.c | both | rejected cerastes-unsupported_annotation @ L11 | 11 | 5.1 row A (K4) |  |
| N/const_array_reject_owns_range_param.c | both | rejected cerastes-unsupported_annotation @ L9 | 11 | K5's front line (calibrated on the frozen C1: independent of K) |  |
| N/const_array_reject_ptr_global_init.c | both | rejected cerastes-unsupported_expression @ L9 | 11 | 3.4 address_target / K12 | U |
| N/const_array_reject_struct_member_init.c | both | rejected cerastes-unsupported_expression @ L12 | 11 | 3.4 / K12 (a member) | U |
| N/const_array_reject_return_decay.c | both | rejected cerastes-unsupported_expression @ L12 | 11 | K2: Return | U |
| N/const_array_reject_compare_decay.c | both | rejected cerastes-unsupported_expression @ L12 | 11 | K2: comparison | U |
| N/const_array_reject_pure.c | both | rejected cerastes-unsupported_expression @ L13 | 11 | 3.5 spec_scan_expr (K6) | U |
| N/const_array_reject_old.c | both | rejected cerastes-unsupported_annotation @ L12 | 11 | K7 (old) | U |
| N/const_array_reject_main_contract.c | both | rejected cerastes-unsupported_annotation @ L11 | 11 | K9 | U |
| N/const_array_reject_bodyless.c | both | rejected cerastes-unsupported_annotation @ L11 | 11 | K8 | U |
| N/const_array_reject_decreases.c | both | rejected cerastes-unsupported_annotation @ L12 | 11 | K7 (decreases) | U |
| N/const_array_reject_quantifier.c | both | rejected cerastes-unsupported_annotation @ L17 | 11 | K7 (quantifier / pure application) | U |
| N/const_array_reject_memcpy_source.c | both | rejected cerastes-byte_range @ L14 | 11 | D3: byte_argument | U |
| N/const_array_reject_cast_away_c.c | both | rejected cerastes-unsupported_expression @ L12 | 11 | cast-away family (probe b3) |  |
| N/const_array_reject_cast_to_integer.c | both | rejected cerastes-unsupported_expression @ L12 | 11 | cast-away family (uintptr round trip, c4) | U |
| N/const_array_reject_const_cast.cpp | C++ | rejected cerastes-unsupported_expression @ L12 | 11 | cast-away family (probe c1) |  |
| N/const_array_reject_const_cast_store.cpp | C++ | rejected cerastes-unsupported_expression @ L12 | 11 | cast-away family (probe c1.cpp) |  |
| N/const_array_reject_free_cast.c | both | rejected cerastes-unsupported_expression @ L13 | 11 | probe c5: free of a const pointee | U |
| N/const_array_reject_write_global.c | both | rejected expr_not_a_modifiable_lvalue @ L12 | 11 | K3 (never reached): the write family |  |
| N/const_array_reject_write_static_local.c | both | rejected expr_not_a_modifiable_lvalue @ L11 | 11 | K3 (never reached) |  |
| N/const_array_reject_write_local.c | both | rejected expr_not_a_modifiable_lvalue @ L11 | 11 | item 11 (a): a write is the front end's error |  |
| N/const_array_reject_memset_into.c | both | rejected incompatible_param @ L13 | 11 | memset/strcpy into K |  |
| N/const_array_reject_strcpy_into.c | both | rejected incompatible_param @ L13 | 11 | memset/strcpy into K |  |
| N/const_array_reject_string_file.c | both | rejected cerastes-unsupported_declaration @ L9; warn #177 @ L9 | 11 | string initializer (item 2's rule, C1's predicate) | U |
| N/const_array_reject_extern.c | C | rejected cerastes-unsupported_declaration @ L9 | 11 | make_global's 'defined in another translation unit' | U |
| N/const_array_reject_fold_pointer.c | C | rejected cerastes-unsupported_expression @ L13 | 11 | rule E / T-FOLD (5.2) | U |
| const_array_libc_strlen.c | both | verified | 6 | libc strlen over K (string atom of a trusted contract) | U |
| N/const_array_libc_strlen_wrong.c | both | error postcondition @ L14 | 6 |  |  |
| const_array_libc_strcmp.c | both | verified | 6 | libc strcmp over two read-only blocks (two lent sites of different roots) |  |
| N/const_array_libc_strcmp_equal_lengths.c | both | error postcondition @ L22 | 6 |  |  |
| const_array_long_256.c | both | verified | 11 | one value row per element at scale (256) |  |
| N/const_array_long_256_wrong.c | both | error check @ L20 | 11 | the last value row at scale |  |
| N/const_array_reject_atomic.c | C | rejected cerastes-unsupported_type @ L9 | 11 | const_array_gate row 0 (_Atomic) |  |
| N/const_array_reject_pure_arg.c | both | rejected cerastes-unsupported_annotation @ L17 | 11 | K7 (an Apply argument) | U |
| N/const_array_reject_store_pointer.c | both | rejected cerastes-unsupported_expression @ L14 | 11 | K2: a store's value | U |
| N/const_array_reject_predicate.c | both | rejected cerastes-predicate @ L10 | 11 | K6 (predicate) | U |
| N/const_array_reject_lemma.c | both | rejected cerastes-unsupported_expression @ L11 | 11 | K6 (lemma) | U |
