# Readers of a constant (C2); lines at 96b99e7772.  C1 = meets_c1 (silent) or kept_constant (reports).

encode.cpp:1314 check_array_parameter_bound: asks C1 here (meets_c1 on the literal under the cast; else check_array_bound_constant)
encode.cpp:1315 check_array_parameter_bound: asks C1 here (meets_c1 on the literal under the cast; else check_array_bound_constant)
encode.cpp:1382 check_array_bound_constant: asks C1 here (added) (kept_constant for a bound with no expression; else constant_value)
encode.cpp:1430 check_one_type_bound: asks C1 here (added) (kept_constant; meets_c1 on the literal under the cast)
encode.cpp:1431 check_one_type_bound: asks C1 here (added) (kept_constant; meets_c1 on the literal under the cast)
encode.cpp:1456 check_one_type_bound: asks C1 here (added) (kept_constant; meets_c1 on the literal under the cast)
encode.cpp:1790 decayed_array_variable: asks C1 here (added) (meets_c1 before the address constant's variable)
encode.cpp:1791 decayed_array_variable: asks C1 here (added) (meets_c1 before the address constant's variable)
encode.cpp:1793 decayed_array_variable: asks C1 here (added) (meets_c1 before the address constant's variable)
encode.cpp:3692 folded_const_element: asks through decimal_value (kept_constant)
encode.cpp:3693 folded_const_element: asks through decimal_value (kept_constant)
encode.cpp:3694 folded_const_element: asks through decimal_value (kept_constant)
encode.cpp:3698 folded_const_element: asks through decimal_value (kept_constant)
encode.cpp:3792 addressed_globals_made: reads no value: only asks whether the named global exists
encode.cpp:3796 addressed_globals_made: reads no value: only asks whether the named global exists
encode.cpp:3937 folded_const_member_element: asks through decimal_value
encode.cpp:3938 folded_const_member_element: asks through decimal_value
encode.cpp:3939 folded_const_member_element: asks through decimal_value
encode.cpp:3941 folded_const_member_element: asks through decimal_value
encode.cpp:4143 detect_array_address_test: reads no value: a diagnostic over a program that is refused; the address constant has an expression
encode.cpp:4144 detect_array_address_test: reads no value: a diagnostic over a program that is refused; the address constant has an expression
encode.cpp:4145 detect_array_address_test: reads no value: a diagnostic over a program that is refused; the address constant has an expression
encode.cpp:4149 detect_array_address_test: reads no value: a diagnostic over a program that is refused; the address constant has an expression
encode.cpp:4220 detect_array_address_test: reads no value: a diagnostic over a program that is refused; the address constant has an expression
encode.cpp:4222 detect_array_address_test: reads no value: a diagnostic over a program that is refused; the address constant has an expression
encode.cpp:4224 detect_array_address_test: reads no value: a diagnostic over a program that is refused; the address constant has an expression
encode.cpp:4226 detect_array_address_test: reads no value: a diagnostic over a program that is refused; the address constant has an expression
encode.cpp:4294 collect_array_elems: judges its list (judge_list, C1 (e)); elements read by array_element_value (constant_initializer) or the global reader's kept_constant
encode.cpp:4772 literal_is_program_text: record 0075 item 10 (d); C1 asked by its callers (literal_block, written_string_operand)
encode.cpp:4773 literal_is_program_text: record 0075 item 10 (d); C1 asked by its callers (literal_block, written_string_operand)
encode.cpp:4781 literal_is_program_text: record 0075 item 10 (d); C1 asked by its callers (literal_block, written_string_operand)
encode.cpp:4782 literal_is_program_text: record 0075 item 10 (d); C1 asked by its callers (literal_block, written_string_operand)
encode.cpp:4825 literal_is_program_text: record 0075 item 10 (d); C1 asked by its callers (literal_block, written_string_operand)
encode.cpp:4848 macro_body_is_literals: record 0075 item 10 (d); string_array_elems asks C1 first
encode.cpp:4849 macro_body_is_literals: record 0075 item 10 (d); string_array_elems asks C1 first
encode.cpp:4908 macro_body_is_literals: record 0075 item 10 (d); string_array_elems asks C1 first
encode.cpp:4928 string_array_elems: asks C1 here (added) (kept_constant before bytes and length)
encode.cpp:4958 string_array_elems: asks C1 here (added) (kept_constant before bytes and length)
encode.cpp:4959 string_array_elems: asks C1 here (added) (kept_constant before bytes and length)
encode.cpp:4968 string_array_elems: asks C1 here (added) (kept_constant before bytes and length)
encode.cpp:5051 array_initializer: reads no value: hands the list to a collector or string_array_elems
encode.cpp:5236 collect_matrix_elems: judges its list (judge_list, C1 (e))
encode.cpp:5259 collect_matrix_elems: judges its list (judge_list, C1 (e))
encode.cpp:5412 lone_zero_chain: asks C1 here (added) (meets_c1; silent: not a lone zero otherwise)
encode.cpp:5413 lone_zero_chain: asks C1 here (added) (meets_c1; silent: not a lone zero otherwise)
encode.cpp:5417 lone_zero_chain: asks C1 here (added) (meets_c1; silent: not a lone zero otherwise)
encode.cpp:5420 lone_zero_chain: asks C1 here (added) (meets_c1; silent: not a lone zero otherwise)
encode.cpp:5434 lone_zero_spelling_ok: asks C1 here (added) (meets_c1; silent)
encode.cpp:5437 lone_zero_spelling_ok: asks C1 here (added) (meets_c1; silent)
encode.cpp:5444 lone_zero_spelling_ok: asks C1 here (added) (meets_c1; silent)
encode.cpp:5445 lone_zero_spelling_ok: asks C1 here (added) (meets_c1; silent)
encode.cpp:5767 literal_node_of: reads no value: finds the string node; literal_block asks before its bytes
encode.cpp:5776 literal_node_of: reads no value: finds the string node; literal_block asks before its bytes
encode.cpp:5777 literal_node_of: reads no value: finds the string node; literal_block asks before its bytes
encode.cpp:5778 literal_node_of: reads no value: finds the string node; literal_block asks before its bytes
encode.cpp:5833 literal_of_decay: reads no value: finds the string node
encode.cpp:5834 literal_of_decay: reads no value: finds the string node
encode.cpp:5850 literal_check: record 0075 item 10 (d); literal_block asks C1
encode.cpp:5851 literal_check: record 0075 item 10 (d); literal_block asks C1
encode.cpp:5871 ro_site_key: reads no value: an address constant with its expression (a), for a site's key
encode.cpp:5872 ro_site_key: reads no value: an address constant with its expression (a), for a site's key
encode.cpp:5873 ro_site_key: reads no value: an address constant with its expression (a), for a site's key
encode.cpp:5875 ro_site_key: reads no value: an address constant with its expression (a), for a site's key
encode.cpp:6199 literal_block: asks C1 here (added) (kept_constant before the bytes)
encode.cpp:6200 literal_block: asks C1 here (added) (kept_constant before the bytes)
encode.cpp:6205 literal_block: asks C1 here (added) (kept_constant before the bytes)
encode.cpp:8006 same_count_node: asks through constant_value (kept_constant)
encode.cpp:8007 same_count_node: asks through constant_value (kept_constant)
encode.cpp:11808 contract_constant: reads no value: collects the names that a constant holds
encode.cpp:11811 contract_constant: reads no value: collects the names that a constant holds
encode.cpp:11813 contract_constant: reads no value: collects the names that a constant holds
encode.cpp:11814 contract_constant: reads no value: collects the names that a constant holds
encode.cpp:11818 contract_constant: reads no value: collects the names that a constant holds
encode.cpp:11820 contract_constant: reads no value: collects the names that a constant holds
encode.cpp:11821 contract_constant: reads no value: collects the names that a constant holds
encode.cpp:11826 contract_constant: reads no value: collects the names that a constant holds
encode.cpp:11843 contract_constant: reads no value: collects the names that a constant holds
encode.cpp:11882 contract_init: reads no value: names in contracts
encode.cpp:12127 contract_expr: reads no value: names in contracts
encode.cpp:14179 read_value_clause: reads no value: peels to the written expression, which is encoded (constant -> kept_constant)
encode.cpp:15032 pure_value: reads no value: asks the kind only; the value is read by constant
encode.cpp:15196 pure_argument_local: reads no value: asks the kind and whether an expression stands behind it
encode.cpp:18612 literal: asks through constant_value (kept_constant at its top)
encode.cpp:18622 constant_text: asks through its callers, each behind kept_constant (constant_value, the global readers, enum_info); a bound of a local type keeps the value checked against the encoded expression by the internal guard
encode.cpp:18624 constant_text: asks through its callers, each behind kept_constant (constant_value, the global readers, enum_info); a bound of a local type keeps the value checked against the encoded expression by the internal guard
encode.cpp:18708 constant: asks through constant_value
encode.cpp:18753 constant_value: asks C1 here (already kept_constant)
encode.cpp:18758 constant_value: asks C1 here (already kept_constant)
encode.cpp:18762 constant_value: asks C1 here (already kept_constant)
encode.cpp:18763 constant_value: asks C1 here (already kept_constant)
encode.cpp:18916 constant_value: asks C1 here (already kept_constant)
encode.cpp:19343 scan_for_skip: reads no value: follows the expression (skip or not)
encode.cpp:19476 static_assertion_condition: asks C1 here (already kept_constant); (record 0020 item 5's exception: a library call)
encode.cpp:19486 static_assertion_condition: asks C1 here (already kept_constant); (record 0020 item 5's exception: a library call)
encode.cpp:19966 local_const_use: asks through constant_initializer
encode.cpp:20292 encode_named_variable: asks through constant_initializer
encode.cpp:20317 encode_named_variable: asks through constant_initializer
encode.cpp:20735 address_target: asks C1 here (added) (kept_constant)
encode.cpp:21044 read_global_init: asks through constant_initializer / decimal_value / address_target (kept_constant added there)
encode.cpp:21067 read_global_init: asks through constant_initializer / decimal_value / address_target (kept_constant added there)
encode.cpp:21902 read_struct_global_init: asks C1 here (already kept_constant) (not edited: S15's)
encode.cpp:21926 read_struct_global_init: asks C1 here (already kept_constant) (not edited: S15's)
encode.cpp:22082 is_array_decay_constant: asks through decayed_array_variable / address_constant (meets_c1 / kept_constant)
encode.cpp:22181 read_array_element: asks C1 here (already kept_constant) (not edited: S15's)
encode.cpp:22205 read_array_element: asks C1 here (already kept_constant) (not edited: S15's)
encode.cpp:22569 read_array_global_init: reads no value: tests an expression for names (not edited: S15's)
encode.cpp:22796 static_local_decl: reads no value: names test (S15's)
encode.cpp:22840 static_const_scalar_local: asks through constant_initializer
encode.cpp:22875 static_const_scalar_local: asks through constant_initializer
encode.cpp:23520 exempt_tree: reads no value: walks the written expression
encode.cpp:23521 exempt_tree: reads no value: walks the written expression
encode.cpp:23523 exempt_tree: reads no value: walks the written expression
encode.cpp:23535 mention_constant: reads no value: names a specification mentions
encode.cpp:23538 mention_constant: reads no value: names a specification mentions
encode.cpp:23541 mention_constant: reads no value: names a specification mentions
encode.cpp:23546 mention_constant: reads no value: names a specification mentions
encode.cpp:23550 mention_constant: reads no value: names a specification mentions
encode.cpp:23577 mention_constant: reads no value: names a specification mentions
encode.cpp:23613 mention_init: reads no value: names
encode.cpp:23697 mention_expr: reads no value: names
encode.cpp:23887 bound_named_variable: asks through bound_constant
encode.cpp:23963 bound_form: asks through bound_constant
encode.cpp:24436 encode_named_enumerator: asks C1 here (already kept_constant)
encode.cpp:24490 encode_named_enumerator: asks C1 here (already kept_constant)
encode.cpp:24723 expr_node: asks through fn_table_element (decimal_value)
encode.cpp:25676 global_member_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25680 global_member_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25681 global_member_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25682 global_member_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25686 global_member_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25691 global_member_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25726 global_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25730 global_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25731 global_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25732 global_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25736 global_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:25740 global_of_address_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:26929 byte_argument: reads no value: follows the expression of an address constant (a)
encode.cpp:26930 byte_argument: reads no value: follows the expression of an address constant (a)
encode.cpp:26932 byte_argument: reads no value: follows the expression of an address constant (a)
encode.cpp:27377 is_string_literal_argument: reads no value: asks the kind only; the argument is then read, which asks
encode.cpp:27381 is_string_literal_argument: reads no value: asks the kind only; the argument is then read, which asks
encode.cpp:27386 is_string_literal_argument: reads no value: asks the kind only; the argument is then read, which asks
encode.cpp:27387 is_string_literal_argument: reads no value: asks the kind only; the argument is then read, which asks
encode.cpp:27961 old_c_form: reads no value: an address constant with its expression (a), read by name
encode.cpp:27963 old_c_form: reads no value: an address constant with its expression (a), read by name
encode.cpp:27964 old_c_form: reads no value: an address constant with its expression (a), read by name
encode.cpp:27965 old_c_form: reads no value: an address constant with its expression (a), read by name
encode.cpp:27967 old_c_form: reads no value: an address constant with its expression (a), read by name
encode.cpp:28442 argument_form_node: reads no value: hands on the written expression
encode.cpp:28446 argument_form_node: reads no value: hands on the written expression
encode.cpp:28447 argument_form_node: reads no value: hands on the written expression
encode.cpp:30447 pointer_conversion: asks through decimal_value (not edited: S15's)
encode.cpp:30448 pointer_conversion: asks through decimal_value (not edited: S15's)
encode.cpp:30449 pointer_conversion: asks through decimal_value (not edited: S15's)
encode.cpp:30451 pointer_conversion: asks through decimal_value (not edited: S15's)
encode.cpp:31812 names_fn_array: reads no value: asks names, for a refusal text
encode.cpp:31817 names_fn_array: reads no value: asks names, for a refusal text
encode.cpp:31818 names_fn_array: reads no value: asks names, for a refusal text
encode.cpp:31820 names_fn_array: reads no value: asks names, for a refusal text
encode.cpp:31893 fn_source: asks C1 here (added) (meets_c1 for the null constant; the routine forms need an expression (a))
encode.cpp:31897 fn_source: asks C1 here (added) (meets_c1 for the null constant; the routine forms need an expression (a))
encode.cpp:31919 fn_source: asks C1 here (added) (meets_c1 for the null constant; the routine forms need an expression (a))
encode.cpp:31920 fn_source: asks C1 here (added) (meets_c1 for the null constant; the routine forms need an expression (a))
encode.cpp:31937 fn_source: asks C1 here (added) (meets_c1 for the null constant; the routine forms need an expression (a))
encode.cpp:31943 fn_source: asks C1 here (added) (meets_c1 for the null constant; the routine forms need an expression (a))
encode.cpp:31955 fn_source: asks C1 here (added) (meets_c1 for the null constant; the routine forms need an expression (a))
encode.cpp:33357 call_arguments: reads no value: keeps the constant node to compare identity
encode.cpp:34307 is_value_root: reads no value: asks the kind only
encode.cpp:34475 struct_value_node: asks through aggregate_value (unfold_aggregate, collect_init_elems: judge_list)
encode.cpp:34654 scalar_literal_value: asks through constant_initializer
encode.cpp:34656 scalar_literal_value: asks through constant_initializer
encode.cpp:34720 literal_element_write: reads no value: looks for a write in run-time elements
encode.cpp:34728 literal_element_write: reads no value: looks for a write in run-time elements
encode.cpp:34864 array_literal_decay: asks through collect_array_elems (judge_list)
encode.cpp:35108 value_from_init: asks through aggregate_value
encode.cpp:36016 seq_opcode: asks C1 here (added) (only a written literal, meets_c1; silent)
encode.cpp:36017 seq_opcode: asks C1 here (added) (only a written literal, meets_c1; silent)
encode.cpp:36021 seq_opcode: asks C1 here (added) (only a written literal, meets_c1; silent)
encode.cpp:38433 heap_is_null: asks C1 here (added) (meets_c1; silent)
encode.cpp:38437 heap_is_null: asks C1 here (added) (meets_c1; silent)
encode.cpp:38438 heap_is_null: asks C1 here (added) (meets_c1; silent)
encode.cpp:39861 folded_sizeof: reads no value: follows the expression
encode.cpp:39862 folded_sizeof: reads no value: follows the expression
encode.cpp:39866 folded_sizeof: reads no value: follows the expression
encode.cpp:39946 counted_size: asks through decimal_value
encode.cpp:39947 counted_size: asks through decimal_value
encode.cpp:40008 counted_size: asks through decimal_value
encode.cpp:40015 counted_size: asks through decimal_value
encode.cpp:40072 counted_size: asks through decimal_value
encode.cpp:40417 allocation_view: asks through decimal_value
encode.cpp:40418 allocation_view: asks through decimal_value
encode.cpp:40427 allocation_view: asks through decimal_value
encode.cpp:40549 heap_call: reads no value: follows the expression of an address constant
encode.cpp:40550 heap_call: reads no value: follows the expression of an address constant
encode.cpp:40552 heap_call: reads no value: follows the expression of an address constant
encode.cpp:41986 ghost_declaration: asks through the ghost initializer's reader (constant)
encode.cpp:42553 lemma_local: asks through the lemma's reader (constant)
encode.cpp:42874 lemma_walk_expr: reads no value: asks the kind only
encode.cpp:42927 lemma_walk_init: reads no value: asks the kind only
encode.cpp:44388 fn_initial_constant: asks through kept_constant in its callers and fn_source
encode.cpp:44398 fn_initial_constant: asks through kept_constant in its callers and fn_source
encode.cpp:44409 fn_initial_constant: asks through kept_constant in its callers and fn_source
encode.cpp:44412 fn_initial_constant: asks through kept_constant in its callers and fn_source
encode.cpp:44448 automatic_fn_initial: asks through fn_source
encode.cpp:44513 fn_table_element: asks through decimal_value
encode.cpp:44514 fn_table_element: asks through decimal_value
encode.cpp:44515 fn_table_element: asks through decimal_value
encode.cpp:44519 fn_table_element: asks through decimal_value
encode.cpp:44552 fn_table_element: asks through decimal_value
encode.cpp:44553 fn_table_element: asks through decimal_value
encode.cpp:44554 fn_table_element: asks through decimal_value
encode.cpp:44591 initializer: asks through constant
encode.cpp:44617 initializer: asks through constant
encode.cpp:44707 constant_initializer: asks through constant
encode.cpp:44913 collect_struct_array_slots: judges its list (judge_list, C1 (e))
encode.cpp:44937 collect_struct_array_slots: judges its list (judge_list, C1 (e))
encode.cpp:45021 collect_deep_slots: judges its list (judge_list, C1 (e))
encode.cpp:45047 collect_deep_slots: judges its list (judge_list, C1 (e))
encode.cpp:45346 collect_init_elems: judges its list (judge_list, C1 (e)); elements read by init_element_value or a global reader's kept_constant
encode.cpp:45404 collect_init_elems: judges its list (judge_list, C1 (e)); elements read by init_element_value or a global reader's kept_constant
encode.cpp:45480 collect_init_elems: judges its list (judge_list, C1 (e)); elements read by init_element_value or a global reader's kept_constant
encode.cpp:45482 collect_init_elems: judges its list (judge_list, C1 (e)); elements read by init_element_value or a global reader's kept_constant
encode.cpp:45594 collect_init_elems: judges its list (judge_list, C1 (e)); elements read by init_element_value or a global reader's kept_constant
encode.cpp:45596 collect_init_elems: judges its list (judge_list, C1 (e)); elements read by init_element_value or a global reader's kept_constant
encode.cpp:45610 collect_init_elems: judges its list (judge_list, C1 (e)); elements read by init_element_value or a global reader's kept_constant
encode.cpp:46173 unfold_aggregate: opens enk_initializer only (opening enk_temp_init would verify three rejected tests); the list it hands on is judged by the collector
encode.cpp:46175 unfold_aggregate: opens enk_initializer only (opening enk_temp_init would verify three rejected tests); the list it hands on is judged by the collector
encode.cpp:46260 struct_initializer: asks through unfold_aggregate, collect_init_elems (judge_list)
encode.cpp:46592 list_names_variable: reads no value: names
encode.cpp:46608 folded_own_initializer: reads no value: names a list's variable
encode.cpp:46612 folded_own_initializer: reads no value: names a list's variable
encode.cpp:46618 folded_own_initializer: reads no value: names a list's variable
encode.cpp:46619 folded_own_initializer: reads no value: names a list's variable
encode.cpp:46689 initialize_local: reads no value: keeps the constant for its later reader
encode.cpp:46691 initialize_local: reads no value: keeps the constant for its later reader
encode.cpp:46693 initialize_local: reads no value: keeps the constant for its later reader
encode.cpp:47472 folded_original: reads no value: follows the expression
encode.cpp:47495 is_plain_zero: asks through is_zero_constant (meets_c1)
encode.cpp:47510 is_plain_zero: asks through is_zero_constant (meets_c1)
encode.cpp:47511 is_plain_zero: asks through is_zero_constant (meets_c1)
encode.cpp:47593 glibc_assert_condition: reads no value: requires the sizeof expression (a)
encode.cpp:48315 byte_param_in_expr: reads no value: follows the expression
encode.cpp:48592 is_zero_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:48597 is_zero_constant: asks C1 here (added) (meets_c1; silent)
encode.cpp:48618 names_local: reads no value: follows the expression
encode.cpp:48658 names_object: reads no value: follows the expression
encode.cpp:48909 discarded_value_with_effect: asks through is_zero_constant
encode.cpp:48910 discarded_value_with_effect: asks through is_zero_constant
encode.cpp:48980 effect_in_unevaluated: reads no value: follows the expression
encode.cpp:49060 typeof_or_sizeof_of_expression: reads no value: follows the expression
encode.cpp:49509 switch_statement: asks C1 here (already kept_constant) (enumerator case values); constant_text behind it
encode.cpp:50318 enumeration_operand: reads no value: classifies an enumeration operand; its value is read by constant
encode.cpp:50401 enumerator_literal: asks through enum_info (kept_constant on every enumerator)
encode.cpp:50503 peel_implicit: reads no value: follows the expression
encode.cpp:50504 peel_implicit: reads no value: follows the expression
encode.cpp:50505 peel_implicit: reads no value: follows the expression
encode.cpp:50507 peel_implicit: reads no value: follows the expression
encode.cpp:50691 integer_constant_operand: asks through constant_int128 (meets_c1)
encode.cpp:50692 integer_constant_operand: asks through constant_int128 (meets_c1)
encode.cpp:50696 integer_constant_operand: asks through constant_int128 (meets_c1)
encode.cpp:50705 constant_int128: asks C1 here (added) (meets_c1; silent)
encode.cpp:51131 same_pure_expr: asks through decimal_value
encode.cpp:51132 same_pure_expr: asks through decimal_value
encode.cpp:51215 same_named_constant: reads no value: compares identities and follows the expression
encode.cpp:51216 same_named_constant: reads no value: compares identities and follows the expression
encode.cpp:51440 detect_int_in_truth: asks through constant_int128
encode.cpp:51441 detect_int_in_truth: asks through constant_int128
encode.cpp:51446 detect_int_in_truth: asks through constant_int128
encode.cpp:51525 unfold_generated: reads no value: follows the expression
encode.cpp:51552 detect_constant_logical_operand: asks through constant_int128
encode.cpp:51553 detect_constant_logical_operand: asks through constant_int128
encode.cpp:51696 literal_or_enumerator: asks C1 here (added) (meets_c1 for a literal; silent)
encode.cpp:51697 literal_or_enumerator: asks C1 here (added) (meets_c1 for a literal; silent)
encode.cpp:51701 literal_or_enumerator: asks C1 here (added) (meets_c1 for a literal; silent)
encode.cpp:51718 literal_or_enumerator: asks C1 here (added) (meets_c1 for a literal; silent)
encode.cpp:51719 literal_or_enumerator: asks C1 here (added) (meets_c1 for a literal; silent)
encode.cpp:51720 literal_or_enumerator: asks C1 here (added) (meets_c1 for a literal; silent)
encode.cpp:51721 literal_or_enumerator: asks C1 here (added) (meets_c1 for a literal; silent)
encode.cpp:52095 reject_enumeration_sign_compare: reads no value: diagnostic about signs: follows the expression
encode.cpp:52096 reject_enumeration_sign_compare: reads no value: diagnostic about signs: follows the expression
encode.cpp:52098 reject_enumeration_sign_compare: reads no value: diagnostic about signs: follows the expression
encode.cpp:52174 switch_enumeration: reads no value: follows the expression
encode.cpp:52175 switch_enumeration: reads no value: follows the expression
encode.cpp:52176 switch_enumeration: reads no value: follows the expression
encode.cpp:52178 switch_enumeration: reads no value: follows the expression
encode.cpp:52209 integer_text: the digits alone; every caller asks C1 (silent readers: meets_c1)
encode.cpp:52211 integer_text: the digits alone; every caller asks C1 (silent readers: meets_c1)
encode.cpp:52218 decimal_value: asks C1 here (already kept_constant)
encode.cpp:52248 constant_as_written: (removed: replaced by meets_c1)
encode.cpp:52319 is_enumerator_node: reads no value: asks is_enumerator (a listed definition)
encode.cpp:52621 Encoder::enum_info: asks C1 here (added) (kept_constant before each enumerator's value)
annotation_checks.cpp:178 collect: reads no value: routines named by address constants
annotation_checks.cpp:676 address_constant_routine: reads no value: names a routine
annotation_checks.cpp:678 address_constant_routine: reads no value: names a routine
annotation_checks.cpp:741 check_old_in_spec_body: reads no value: names a callee
annotation_checks.cpp:746 check_old_in_spec_body: reads no value: names a callee
annotation_checks.cpp:1032 scan_on_expr: reads no value: names a callee / routine
annotation_checks.cpp:1051 scan_on_expr: reads no value: names a callee / routine
annotation_checks.cpp:1154 strip_to_call_candidate: reads no value: follows the expression of a folded call
annotation_checks.cpp:1155 strip_to_call_candidate: reads no value: follows the expression of a folded call
annotation_checks.cpp:1156 strip_to_call_candidate: reads no value: follows the expression of a folded call
annotation_checks.cpp:1158 strip_to_call_candidate: reads no value: follows the expression of a folded call
annotation_checks.cpp:1178 dependent: reads no value: asks the kind only
annotation_checks.cpp:3707 body_on_expr: reads no value: names a callee
annotation_checks.cpp:3712 body_on_expr: reads no value: names a callee
annotation_checks.cpp:4128 small_constant_value: asks C1 here (added) (b) only: a written literal
annotation_checks.cpp:4133 small_constant_value: asks C1 here (added) (b) only: a written literal
expr_tree.cpp:188 dynamic_init_child: reads no value: prints the listing
expr_tree.cpp:190 dynamic_init_child: reads no value: prints the listing
expr_tree.cpp:191 dynamic_init_child: reads no value: prints the listing
expr_tree.cpp:381 node: reads no value: prints the listing
render.cpp:316 render_constant: reads no value: prints a diagnostic or listing
walker.cpp:624 on_constant: reads no value: the IL listing
walker.cpp:630 on_constant: reads no value: the IL listing

## ck_string branches without a collector
encode.cpp:literal_is_program_text/macro_body_is_literals: kind tests of record 0075 item 10 (d), callers ask C1.
encode.cpp:array_initializer (from_string) -> string_array_elems (asks).
encode.cpp:read_array_global_init (22556, 22576) -> string_array_elems (asks; function not edited).
encode.cpp:bound_constant (operand only) -> meets_c1.
encode.cpp:contract_constant, mention_constant: names only.
encode.cpp:is_string_literal_argument: kind only.
encode.cpp:array_literal_decay (34876): refusal text only.

## New readers added by this commit
encode.cpp ReadThroughExpression (callers struct_initializer, aggregate_value): compares a folded aggregate with the list of the `const` object that its expression names (copied_object_list: meets_c1 on that list) or with zero for `S()`; vouches the folded constants while it lives.
encode.cpp judge_list: entry of collect_array_elems, collect_matrix_elems, collect_struct_array_slots, collect_deep_slots, collect_init_elems (not in the read_*_global_init functions: S15's).
encode.cpp check_vouched_constants (C3): the last gate; no value is taken from it.

## Questions 2018, 2020, 2021 (edg-backend-C2); lines of S/dev/src/backend/encode.cpp at frozen/dev17
`null_as_written` and `address_as_written` answer true for a constant with no expression, so C1 is asked in the same function: every call stands behind `meets_c1(c) &&` on its own line, or the line named.
A computed null or address is a note (`note_constant_not_kept`), printed behind every other refusal, and the value goes on as before; it fails the run.

encode.cpp:5485 lone_zero_written (the designated-member chain that writes no leaf): same line
encode.cpp:18861 constant_value, null: same line
encode.cpp:20949 address_target, address as initial value, element, member: same line
encode.cpp:21087 read_global_init, null: same line
encode.cpp:21942 read_struct_global_init, null leaf: same line
encode.cpp:22240 read_array_element, null element: same line
encode.cpp:26610 global_member_of_address_constant: same condition; else the general road encodes
encode.cpp:26661 global_of_address_constant: same condition; else the general road encodes
encode.cpp:31383 conversion (int zero to pointer): same line
encode.cpp:32869 fn_source, null function pointer: `null_constant` just above asks meets_c1
encode.cpp:34818 read_variable_markers (owning, marked: "starts null"): same line
encode.cpp:39388 heap_is_null (contracts, fold): same line
encode.cpp:47260, 47267 judged_leaves: the leaf has an expression (C1 (a))
encode.cpp:53954 member_of_const_object (from null_expression and address_expression): a member of a named const object of a verified file, or of a written temporary
encode.cpp:54178, 54241, 54253 inside the two functions: the constant has an expression, or written_zero asks

## Item 3 of the briefing: who judges under (a), with a program (edg-backend-C2)
lone_zero_chain: lone_zero_written at its one site without a spelling check (`{.v = (int)__builtin_strlen("")}` refused; `{.v = 0}` accepted); the other sites ask lone_zero_spelling_ok
global_of/member_of_address_constant: address_as_written, else encoded (`cerastes_live(sizeof(std::string) == 24 ? &g : &g)` refused)
is_plain_zero: its own shape test, no expression or casts over a literal (a hand-written assert expansion with `sizeof(std::string)` refused)
do ... while (0): the condition is encoded (`do {} while (sizeof(std::string) - 24);` refused)
constant_int128: chooses a diagnostic only; the operand is encoded (`x | (sizeof(std::string) - 24)` refused)
seq_opcode: a literal only, M4 (`cerastes_seq_new_((int)sizeof(std::string) - 23, 1)` refused)
is_zero_constant: diagnostics and registration; the comparison or statement is then encoded or refused (`a && (x = sizeof(std::string) - 24)` refused)
Folded lists (0b): judged_leaves; copied_object_list takes an object of a verified file only (no program reaches the system-header case)
Not judged, found by Audit E and left to edg-backend-C3: the operand of sizeof / _Alignof / __typeof__ (B2, question 2026 ff.), C3 (ii)'s string length under a system macro (B1).
