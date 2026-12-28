# T-C: every copy of a constant or an operand in src/ (the compiler's list), pin 9a224d16f2

Line numbers are of 9a224d16f2.  Statement text is read from the source around the line (comments removed; cut at 200).
`[stock only]` / `[cerastes-fe only]`: seen only in that build.  No classification here (il-analyst).

## Method

The compiler's own answer, by two independent means on the pin 9a224d16f2, in a throwaway tree (lane `tc`, never F), clang 21.1.8,
both builds: stock (`cpfe` and `cpfe-cp`, linux-clang-debug) and `cerastes-fe` in cerastes's configuration.
1. AST search (`clang-query-21` over the compile databases, unpatched tree; `S/tools/tc_query.sh`): every `operator=` and
   copy/move construction of `a_constant`, `an_operand`, `an_arg_operand`, and every call of the 23 copy and hand-on functions
   (parts B and C; the seven that take an operand, such as `make_node_from_operand` and `unshared_constant_from_operand`, included).  These are the lines of this table.
2. Deprecation (`S/tools/tc_patch.py --members`: `[[deprecated]]` copy members on `a_constant`, `an_operand`, `an_arg_operand`,
   `an_expr_rescan_info_entry`; `-Wdeprecated-declarations`, keep-going, `-ferror-limit=0`, 0 errors): **the 204 raw-copy
   lines are the same set in both** (0 only-AST, 0 only-deprecation).  A third run with 16 of the functions deprecated too named
   500 call lines, all inside the AST's set (it cannot see calls made inside another deprecated function: 32 more in the AST).
No copy of an `an_arg_operand` or an `an_expr_rescan_info_entry` exists; no `a_constant` is copy-constructed.  No implicit
copy through a containing struct and no copy made in a template instantiation was reported (no "first required here" or
"instantiation of" note).

## A. Raw copies: `=` or copy construction of a `a_constant` or an `an_operand` (copy_constant's own body included): 204 lines

| site | function | kind | statement |
|---|---|---|---|
| c_gen_be.c:3017 | dump_enum_definition | constant = [stock only] | `*next_enum_value = *enum_con;` |
| c_gen_be.c:3035 | dump_enum_definition | constant = [stock only] | `*next_enum_value = *enum_con;` |
| cp_gen_be.c:12142 | gen_enum_definition | constant = [stock only] | `*next_enum_value = *enum_con;` |
| cp_gen_be.c:12257 | gen_enum_definition | constant = [stock only] | `*next_enum_value = *enum_con;` |
| decl_spec.c:6174 | scan_enumerator_list | constant = | `*max_value = *constant;` |
| decl_spec.c:6175 | scan_enumerator_list | constant = | `*min_value = *constant;` |
| decl_spec.c:6178 | scan_enumerator_list | constant = | `*max_value = *constant;` |
| decl_spec.c:6180 | scan_enumerator_list | constant = | `*min_value = *constant;` |
| decls.c:14631 | linkage_specification | constant = | `*string_constant = const_for_curr_token;` |
| expr.c:2072 | rewrite_class_with_default_indexed_property_as_property_ref | operand = | `copy_operand(&new_operand, operand);` |
| expr.c:2098 | reduce_singleton_subscript_list | operand = | `copy_operand(operand_of_arg_list_elem(*p_list), subscript);` |
| expr.c:2230 | scan_subscript_operator | operand = | `operand_2 = *operand_of_arg_list_elem(operand_2_list);` |
| expr.c:2268 | scan_subscript_operator | operand = | `copy_operand(operand_1, &local_operand_1);` |
| expr.c:2430 | scan_subscript_operator | operand = | `copy_operand(operand_1, result);` |
| expr.c:2481 | scan_subscript_operator | operand = | `copy_operand(operand_of_arg_list_elem(alep), &operand_2);` |
| expr.c:3247 | scan_expression_list_context_expr | operand = | `copy_operand(&local_operand, operand);` |
| expr.c:3249 | scan_expression_list_context_expr | operand = | `copy_operand(&local_bound_function_selector, bound_function_selector);` |
| expr.c:3490 | rescan_expression_list_context_expr | operand = | `copy_operand(&local_operand, operand);` |
| expr.c:3492 | rescan_expression_list_context_expr | operand = | `copy_operand(&local_bound_function_selector, bound_function_selector);` |
| expr.c:3692 | scan_call_arguments | operand = | `copy_operand(operand_of_arg_list_elem(arg_list), single_operand);` |
| expr.c:4259 | scan_ctor_arguments | operand = | `copy_operand(operand_of_arg_list_elem(arg_list), simple_result);` |
| expr.c:4277 | scan_ctor_arguments | operand = | `copy_operand(opnd, simple_result);` |
| expr.c:5443 | fold_gnu_call_if_possible | operand = | `copy_operand(op, &orig_op);` |
| expr.c:5580 | scan_expr_for_builtin_choose_expr | operand = | `copy_operand(&operand, result);` |
| expr.c:6791 | adjust_sync_atomic_builtin | operand = | `orig_operand = *target;` |
| expr.c:7334 | adjust_elementwise_or_reduce_builtin | operand copy-construct | `an_operand orig_operand = *target;` |
| expr.c:7460 | adjust_type_generic_builtin | operand copy-construct | `an_operand orig_operand = *target;` |
| expr.c:7521 | adjust_return_type_to_type_of_first_argument | operand copy-construct | `an_operand orig_operand = *target;` |
| expr.c:7681 | adjust_masked_builtin | operand copy-construct | `an_operand orig_operand = *target;` |
| expr.c:7894 | adjust_invoke_pointer_to_member_object | operand = | `copy_operand(&deref_operand, object_operand);` |
| expr.c:7990 | adjust_builtin_call_arguments | operand = | `copy_operand(first_operand, bound_function_selector);` |
| expr.c:8132 | adjust_builtin_call_arguments | operand = | `copy_operand(second_operand, bound_function_selector);` |
| expr.c:8466 | scan_function_call | operand = | `copy_operand(operand, bound_function_selector);` |
| expr.c:8913 | scan_function_call | operand = | `copy_operand(opnd, p_subscript);` |
| expr.c:8980 | scan_function_call | operand = | `orig_operand = *operand;` |
| expr.c:9106 | scan_function_call | operand = | `copy_operand(operand, result);` |
| expr.c:9110 | scan_function_call | operand = | `copy_operand(operand, result);` |
| expr.c:9329 | make_field_selection_operand | operand = | `copy_operand(result, &orig_operand);` |
| expr.c:9698 | process_overloaded_operator_arrow | operand = | `copy_operand(&result, operand);` |
| expr.c:9727 | box_value_type_operand | operand = | `orig_operand = *operand;` |
| expr.c:11437 | scan_field_selection_operator | operand = | `orig_operand = *operand_1;` |
| expr.c:11753 | scan_field_selection_operator | operand = | `copy_operand(operand_1, bound_function_selector) ;` |
| expr.c:12143 | combine_ptr_to_member_operands | operand = | `copy_operand(opnd2, result);` |
| expr.c:12148 | combine_ptr_to_member_operands | operand = | `copy_operand(opnd1, bound_function_selector);` |
| expr.c:12240 | scan_ptr_to_member_operator | operand = | `copy_operand(result, &operand_2);` |
| expr.c:12520 | clone_property_ref_operand | operand = | `copy_operand(&temp_operand, operand);` |
| expr.c:12671 | insert_temporary_initialization | operand = | `orig_operand = *result;` |
| expr.c:12757 | process_property_ref_incr_decr | operand = | `copy_operand(get_result_clone, &operator_result);` |
| expr.c:12762 | process_property_ref_incr_decr | operand = | `copy_operand(operand_clone, result);` |
| expr.c:12768 | process_property_ref_incr_decr | operand = | `orig_operand = *operand;` |
| expr.c:13556 | scan_ampersand_operator | operand copy-construct | `an_operand orig_operand = operand;` |
| expr.c:13625 | scan_ampersand_operator | operand = | `copy_operand(&operand, result);` |
| expr.c:13635 | scan_ampersand_operator | operand = | `copy_operand(&operand, result);` |
| expr.c:13642 | scan_ampersand_operator | operand = | `copy_operand(&operand, result);` |
| expr.c:13652 | scan_ampersand_operator | operand = | `copy_operand(&operand, result);` |
| expr.c:14706 | scan_sizeof_pack_operator | operand = | `copy_operand(&rcblock->expr->extra.rescan_info->saved_operand, result);` |
| expr.c:14726 | scan_sizeof_pack_operator | operand = | `copy_operand(&rcblock->expr->extra.rescan_info->saved_operand, result);` |
| expr.c:14826 | scan_sizeof_pack_operator | operand copy-construct | `an_operand op1 = *result, op2;` |
| expr.c:15488 | scan_sizeof_operator | operand = | `copy_operand(result, &mo1);` |
| expr.c:15957 | scan_offsetof | operand = | `copy_operand(&local_result, &operand);` |
| expr.c:16093 | scan_builtin_addressof | operand = | `copy_operand(&operand, result);` |
| expr.c:16105 | scan_builtin_addressof | operand = | `copy_operand(&operand, result);` |
| expr.c:18617 | scan_decltype_operator | operand copy-construct | `an_operand orig_operand = operand;` |
| expr.c:19821 | scan_type_generic_operator_trailing_arguments | operand = | `copy_operand(&operand, result);` |
| expr.c:22479 | scan_dynamic_cast_operator | operand = | `copy_operand(&operand, result);` |
| expr.c:22523 | scan_dynamic_cast_operator | operand = [stock only] | `copy_operand(&operand, result);` |
| expr.c:26366 | scan_new_operator | operand = | `copy_operand(&nps.gcnew_special_case_operand, result);` |
| expr.c:27802 | check_user_defined_conversions_for_cast | operand = | `orig_operand = *operand;` |
| expr.c:28096 | conv_bound_function_to_pointer_to_member | operand = | `orig_operand = *operand;` |
| expr.c:28172 | bound_function_in_cast | operand = | `orig_operand = *operand;` |
| expr.c:28214 | bound_function_in_cast | operand = | `orig_operand = *operand;` |
| expr.c:28986 | scan_const_cast_operator | operand = | `copy_operand(&operand, result);` |
| expr.c:29520 | process_runtime_checked_safe_cast | operand = | `orig_operand = *operand;` |
| expr.c:29991 | scan_complex_projection | operand = | `copy_operand(&operand, result);` |
| expr.c:30713 | scan_cast_or_expr | operand = | `orig_operand = *result;` |
| expr.c:31699 | scan_functional_notation_type_conversion | operand = | `copy_operand(operand_of_arg_list_elem(supplied_arg_list), result);` |
| expr.c:33703 | complete_comparison_rewrite | operand copy-construct | `an_operand opnd = *result;` |
| expr.c:33710 | complete_comparison_rewrite | operand copy-construct | `an_operand zero_literal, other_opnd = *result;` |
| expr.c:34241 | set_variable_initializer | operand = | `copy_operand(operand, &local_operand);` |
| expr.c:36114 | adjust_void_operand_for_microsoft_void_vs_scalar_conditional | operand = | `orig_operand = *operand;` |
| expr.c:36379 | scan_conditional_operator | operand = | `copy_operand(p_opnd2, &operand_2);` |
| expr.c:36405 | scan_conditional_operator | operand = | `copy_operand(p_opnd3, &operand_3);` |
| expr.c:36414 | scan_conditional_operator | operand = | `copy_operand(&operand_2, &operand_3);` |
| expr.c:37508 | process_microsoft_null_pointer_constant_bug | operand = | `orig_operand = *operand;` |
| expr.c:37548 | process_simple_assignment | operand = | `*result = *operand_1;` |
| expr.c:38293 | scan_compound_assignment_operator | operand = | `copy_operand(&operand_1_clone, result);` |
| expr.c:44880 | scan_pack_index_expr | operand = | `copy_operand(&id_operand, result);` |
| expr.c:45358 | scan_internal_operand | operand = | `*local_result = *internal_opnd_array[n];` |
| expr.c:46818 | scan_expr_full | operand = | `copy_operand(&local_result, &operand);` |
| expr.c:47026 | scan_expr_full | operand = | `copy_operand(&local_bound_function_selector, bound_function_selector);` |
| expr.c:47049 | scan_expr_full | operand = | `copy_operand(&local_result, result);` |
| expr.c:49536 | add_await_to_operand | operand = | `copy_operand(operand, &orig_operand);` |
| expr.c:49553 | add_await_to_operand | operand = | `copy_operand(&orig_operand, &resume_operand);` |
| expr.c:49568 | add_await_to_operand | operand = | `copy_operand(&orig_operand, &suspend_operand);` |
| expr.c:51447 | scan_for_each_expression | operand = | `orig_operand = result;` |
| expr.c:52247 | scan_range_based_for_expression | operand = | `copy_operand(operand_of_arg_list_elem(alep), &result);` |
| expr.c:52312 | expansion_initializer_element_node | operand = | `copy_operand(operand, &orig_operand);` |
| expr.c:52504 | expansion_initializer_operand | operand = | `copy_operand(&rescan_info->saved_operand, operand);` |
| expr.c:52628 | set_expansion_element_binding | operand = | `copy_operand(&converted, &operand);` |
| expr.c:54248 | scan_await_expression | operand = | `copy_operand(&operand, result);` |
| expr.c:54920 | prep_nontype_template_argument_initializer | operand = | `copy_operand(operand, &orig_operand);` |
| expr.c:54990 | check_nontype_template_argument_type | constant = | `operand->variant.constant = *cp;` |
| expr.c:55092 | scan_template_argument_constant_expression | operand = | `arg_operand->operand = result;` |
| expr.c:55381 | nontype_template_arg_is_compatible_with_param_type | operand = | `operand = arg_operand->operand;` |
| expr.c:55416 | copy_nontype_template_arg_operand | operand = | `*operand = arg_operand->operand;` |
| expr.c:56670 | rescan_pack_index_expression | operand = | `copy_operand(&pack_operand, result);` |
| expr.c:57182 | rescan_expr_with_substitution_internal | operand = | `copy_operand(result, &orig_result);` |
| expr.c:60461 | perform_left_fold | operand = | `copy_operand(result, &opnd1);` |
| exprutil.c:1062 | alloc_arg_list_elem_for_operand | operand = | `copy_operand(operand, operand_of_arg_list_elem(icp));` |
| exprutil.c:1519 | extract_operand_from_expression_component | operand = | `copy_operand(icp_operand, operand);` |
| exprutil.c:4205 | clone_operand | operand = | `copy_operand(operand, operand_clone);` |
| exprutil.c:4470 | save_operand_info_in_rescan_info_entry | operand = | `eriep->saved_operand = *operand;` |
| exprutil.c:6559 | force_operand_to_constant_if_possible_full | operand = | `orig_operand = *operand;` |
| exprutil.c:6579 | force_operand_to_constant_if_possible_full | operand = | `orig_operand = *operand;` |
| exprutil.c:6618 | expr_interpret_expression_operand | operand = | `orig_operand = *operand;` |
| exprutil.c:8965 | make_template_param_expr_constant_operand | operand = | `orig_operand = *operand;` |
| exprutil.c:9790 | convert_operand_to_handle_to_cli_string | operand = | `orig_operand = *operand;` |
| exprutil.c:10326 | conv_indefinite_function_to_unknown_dependent_function | operand = | `orig_operand = *operand;` |
| exprutil.c:10391 | cast_overloaded_function | operand = | `orig_operand = *operand;` |
| exprutil.c:10581 | cast_operand_full | operand = | `orig_operand = *operand;` |
| exprutil.c:10949 | base_class_cast_operand | operand = | `orig_operand = *operand;` |
| exprutil.c:11069 | adjust_glvalue_type | operand = | `orig_operand = *operand;` |
| exprutil.c:11143 | conv_reference_cast_operand_to_lvalue_if_necessary | operand = | `orig_operand = *operand;` |
| exprutil.c:11251 | cast_operand_for_reference_cast | operand = | `orig_operand = *operand;` |
| exprutil.c:11355 | adjust_class_prvalue_type | operand = | `orig_operand = *operand;` |
| exprutil.c:13926 | change_template_param_constant_operand_to_lvalue | operand copy-construct | `an_operand orig_operand = *operand;` |
| exprutil.c:14058 | change_nonreal_member_constant_operand_to_lvalue | operand = | `orig_operand = *operand;` |
| exprutil.c:14215 | revert_gcc_rvalue_to_lvalue_if_possible_full | operand = | `orig_operand = *operand;` |
| exprutil.c:14241 | revert_gcc_rvalue_to_lvalue_if_possible_full | operand = | `orig_operand = *operand;` |
| exprutil.c:15258 | valid_node_if_subscript | constant = | `*local_con = *sub_con;` |
| exprutil.c:16213 | prep_generic_operand_full | operand = | `orig_operand = *operand;` |
| exprutil.c:16312 | generic_cast_operand | operand = | `orig_operand = *operand;` |
| exprutil.c:17031 | template_unary_operation | operand = | `copy_operand(operand, result);` |
| exprutil.c:17034 | template_unary_operation | operand = | `copy_operand(operand, result);` |
| exprutil.c:17342 | do_question_operation | operand = | `copy_operand(preserved_operand, result);` |
| exprutil.c:17603 | add_reference_indirection | operand = | `orig_result = *result;` |
| exprutil.c:21113 | take_address_of_or_reference_to_lvalue | operand = | `orig_operand = *operand;` |
| exprutil.c:21359 | take_reference_to_operand | operand = | `orig_operand = *operand;` |
| exprutil.c:21426 | conv_object_pointer_to_lvalue | operand = | `orig_operand = *operand;` |
| exprutil.c:22061 | conv_class_prvalue_operand_to_glvalue | operand copy-construct | `an_operand orig_operand = *operand;` |
| exprutil.c:23328 | conv_glvalue_to_prvalue | operand = | `orig_operand = *operand;` |
| exprutil.c:23667 | do_array_to_pointer_conversion | operand = | `orig_operand = *operand;` |
| exprutil.c:23884 | conv_sym_for_member_operand_to_ptr_to_member | operand = | `orig_operand = *operand;` |
| exprutil.c:23949 | conv_expr_function_designator_to_ptr_to_function | operand = | `orig_operand = *operand;` |
| exprutil.c:24111 | conv_function_designator_to_ptr_to_function | operand = | `orig_operand = *operand;` |
| exprutil.c:24395 | rewrite_property_reference | operand = | `orig_operand = *operand;` |
| exprutil.c:24587 | rewrite_event_operator | operand = | `orig_operand = *lhs;` |
| exprutil.c:24734 | rewrite_event_ref_for_call | operand = | `orig_operand = *operand;` |
| exprutil.c:25092 | convert_function_template_to_single_function_full | operand copy-construct | `an_operand orig_operand = *operand;` |
| exprutil.c:25799 | check_boolean_controlling_expr | operand = | `orig_operand = *operand;` |
| exprutil.c:27770 | substitute_expr | constant = | `*src_cp = *cp;` |
| exprutil.h:584 | copy_from | constant = | `this->variant.constant = src->variant.constant;` |
| folding.c:948 | get_pointer_offset | constant = | `*offset = *constant;` |
| folding.c:971 | set_pointer_offset | constant = | `*constant = *offset;` |
| folding.c:2422 | type_change_constant_full | constant = | `*new_constant = *constant;` |
| il.c:6292 | copy_constant | constant = | `*to = *from;` |
| il.c:21655 | copy_template_param_expr | constant = | `if (alloc_con_3 == NULL) *constant = *constant_3;` |
| il.c:21659 | copy_template_param_expr | constant = | `if (alloc_con_2 == NULL) *constant = *constant_2;` |
| il.c:22767 | copy_template_param_cast_constant | constant = | `if (other_con != NULL) *constant = *other_con;` |
| il.c:23107 | copy_template_param_con | constant = | `*constant = *con;` |
| il_to_str.c:4337 | form_integer_constant | constant = | `*local_con = *constant;` |
| il_to_str.c:4355 | form_integer_constant | constant = | `*local_con = *constant;` |
| interpret.c:26914 | make_interpreter_copy_of_constant | constant = | `*new_con = *con;` |
| interpret.c:37363 | interpret_dynamic_sub_initializers | constant = | `*elem_con = *cp;` |
| lexical.c:28024 | coalesce_and_lookup_generalized_identifier | constant = | `*cp = *fcp;` |
| lower_il.c:4818 | rewrite_address_of_string_as_address_of_variable | constant = [stock only] | `*orig_con = *addr_con;` |
| lower_init.c:458 | do_ptr_to_data_member_arg_promotion_on_node | constant = [stock only] | `*con = *node_constant(expr);` |
| overload.c:5623 | interpret_enable_if_by_param_num | constant = | `*keyed[0] = *args[0];` |
| overload.c:5632 | interpret_enable_if_by_param_num | constant = | `*keyed[p->param_num] = *args[position];` |
| overload.c:5771 | eval_enable_if_attributes | constant = | `*args[k] = opnd->variant.constant;` |
| overload.c:5809 | eval_enable_if_attributes | constant = | `*args[k] = opnd->variant.constant;` |
| overload.c:7436 | try_overloaded_function_match | operand = | `copy_operand(first_arg_op, &synthesized_selector);` |
| overload.c:12744 | combine_unneeded_selector_with_operand | operand = | `orig_operand = *operand;` |
| overload.c:15969 | select_and_prepare_to_call_overloaded_function | operand = | `copy_operand(bound_function_selector, function_operand);` |
| overload.c:16117 | select_and_prepare_to_call_overloaded_function | operand = | `copy_operand(bound_function_selector, function_operand);` |
| overload.c:20587 | f_check_for_operator_overloading | operand = | `copy_operand(&operand_1_clone_2, operand_1);` |
| overload.c:20610 | f_check_for_operator_overloading | operand = | `copy_operand(result, &interm_result);` |
| overload.c:22232 | check_for_move_optimization | operand = | `rvalue_operand = *source_operand;` |
| overload.c:22266 | check_for_move_optimization | operand = | `*source_operand = rvalue_operand;` |
| overload.c:22272 | check_for_move_optimization | operand = | `*source_operand = rvalue_operand;` |
| overload.c:22852 | actualize_class_object_from_braced_init_list_for_bitwise_copy | operand = | `orig_operand = *operand;` |
| overload.c:22906 | prep_class_bitwise_copy_operand | operand = | `orig_operand = *source_operand;` |
| overload.c:23242 | user_convert_operand | operand = | `orig_operand = *operand;` |
| overload.c:23567 | prep_conversion_operand | operand = | `copy_operand(source_operand, &src_copy);` |
| overload.c:24500 | prep_elision_initializer_operand | operand = | `orig_operand = *source_operand;` |
| overload.c:24618 | temp_init_from_operand_full | operand = | `orig_operand = *operand;` |
| overload.c:24740 | convert_operand_into_temp | operand = | `orig_operand = *source_operand;` |
| overload.c:25781 | prep_reference_initializer_operand | operand = | `orig_operand = *source_operand;` |
| overload.c:28667 | prep_list_initializer | operand copy-construct | `an_operand orig_operand = operand;` |
| overload.c:28678 | prep_list_initializer | operand = | `copy_operand(&operand, result);` |
| overload.c:28932 | prep_arg_passed_via_copy_constructor | operand = | `orig_operand = *source_operand;` |
| overload.c:29057 | prep_argument_operand | operand = | `orig_operand = *source_operand;` |
| overload.c:29141 | prep_argument | operand = | `copy_operand(operand_of_arg_list_elem(alep), result);` |
| overload.c:29312 | prep_transparent_union_conversion_operand | operand = | `orig_operand = *source_operand;` |
| overload.c:29388 | copy_init_component | operand = | `copy_operand(orig_op, copy_op);` |
| overload.c:29529 | nontype_templ_arg_of_class_type_matches | operand = | `copy_operand(operand, &opnd);` |
| templates.c:5281 | f_instantiate_template_class | constant = | `saved_const_for_curr_token = const_for_curr_token;` |
| templates.c:5283 | f_instantiate_template_class | constant = | `saved_const_with_curr_tok_spelling = const_with_curr_tok_spelling;` |
| templates.c:5691 | f_instantiate_template_class | constant = | `const_for_curr_token = saved_const_for_curr_token;` |
| templates.c:5693 | f_instantiate_template_class | constant = | `const_with_curr_tok_spelling = saved_const_with_curr_tok_spelling;` |
| templates.c:11903 | instantiate_template_alias | constant = | `saved_const_for_curr_token = const_for_curr_token;` |
| templates.c:11905 | instantiate_template_alias | constant = | `saved_const_with_curr_tok_spelling = const_with_curr_tok_spelling;` |
| templates.c:12060 | instantiate_template_alias | constant = | `const_for_curr_token = saved_const_for_curr_token;` |
| templates.c:12062 | instantiate_template_alias | constant = | `const_with_curr_tok_spelling = saved_const_with_curr_tok_spelling;` |

## B. Calls of copy_constant, copy_constant_full, i_copy_constant_full: 159 lines

| site | function | kind | statement |
|---|---|---|---|
| decls.c:15280 | asm_declaration | copy_constant | `copy_constant(&const_for_curr_token, asm_string);` |
| expr.c:21646 | scan_reflection_operator | copy_constant | `copy_constant(&opnd.variant.constant, con);` |
| expr.c:53036 | call_via_reflections | copy_constant | `copy_constant(&call.variant.constant, result_con);` |
| expr.c:54599 | scan_nonconstant_dimension_expression | copy_constant | `copy_constant(&result.variant.constant, constant);` |
| expr.c:54681 | do_fs_constant_fixup | copy_constant | `copy_constant(cp, old_cp);` |
| expr.c:54683 | do_fs_constant_fixup | copy_constant_full | `(void)copy_constant_full(old_cp, cp, ce_options \| CE_COPIED_CONSTANTS_MAY_BE_SHARED);` |
| expr.c:57491 | scan_member_constant_initializer_expression | copy_constant | `copy_constant(dps->init_state.init_con, constant);` |
| expr.c:57583 | scan_constant_initializer_expression | copy_constant | `copy_constant(string_con, constant);` |
| expr.c:57925 | whole_array_init_possible | copy_constant | `copy_constant(&operand->variant.constant, *result);` |
| expr.c:58267 | scan_case_label_constant | copy_constant | `copy_constant(case_con, orig_constant);` |
| exprutil.c:5084 | make_rescan_operand_full | copy_constant | `copy_constant(cp, constant);` |
| exprutil.c:6132 | alloc_node_for_constant_operand | copy_constant | `copy_constant(con, local_con);` |
| exprutil.c:6905 | extract_constant_from_operand | copy_constant | `copy_constant(&operand->variant.constant, constant);` |
| exprutil.c:8288 | copy_constant_for_operand | copy_constant | `copy_constant(src_constant, dst_constant);` |
| exprutil.c:8666 | make_template_param_object_operand | copy_constant_full | `cp = copy_constant_full(cp, (a_constant *)NULL, CE_SRC_CONSTANT_IS_NOT_ALLOC_IN_IL);` |
| exprutil.c:10068 | cast_node | copy_constant | `copy_constant(node_constant(node), local_con);` |
| exprutil.c:10674 | cast_operand_full | copy_constant | `copy_constant(&operand->variant.constant, local_con);` |
| exprutil.c:18062 | var_constant_value_full | copy_constant_full | `new_con = copy_constant_full(con_val, (a_constant *)NULL, options);` |
| exprutil.c:18544 | make_upc_thread_operand | copy_constant | `copy_constant(constant, &operand->variant.constant);` |
| exprutil.c:18680 | alloc_expr_ctor_dynamic_init | copy_constant_full | `(void)copy_constant_full(folded_con, folded_con, CE_NO_OPTIONS);` |
| exprutil.c:22940 | conv_glvalue_expr_to_prvalue | copy_constant | `copy_constant(node_constant(op1), result_con);` |
| exprutil.c:22982 | conv_glvalue_expr_to_prvalue | copy_constant | `copy_constant(con_expr_value, result_con);` |
| exprutil.c:23153 | conv_glvalue_expr_to_prvalue | copy_constant | `copy_constant(con_expr_value, con_copy);` |
| folding.c:1241 | fold_base_class_cast | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:1447 | fold_derived_class_cast | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:1667 | conv_pointer_to_whatever | copy_constant | `copy_constant(old_constant, new_constant);` |
| folding.c:1834 | fold_pm_base_class_cast | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:1926 | fold_pm_derived_class_cast | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:2013 | conv_ptr_to_member_to_ptr_to_member | copy_constant | `copy_constant(old_constant, new_constant);` |
| folding.c:2028 | conv_ptr_to_member_to_ptr_to_member | copy_constant | `copy_constant(old_constant, new_constant);` |
| folding.c:2088 | conv_integer_to_pointer | copy_constant | `copy_constant(old_constant, new_constant);` |
| folding.c:2299 | type_change_constant_full | copy_constant | `copy_constant(constant, new_constant);` |
| folding.c:2374 | type_change_constant_full | copy_constant | `copy_constant(constant, new_constant);` |
| folding.c:2385 | type_change_constant_full | copy_constant | `copy_constant(constant, new_constant);` |
| folding.c:2448 | type_change_constant_full | copy_constant | `copy_constant(constant, new_constant);` |
| folding.c:2849 | type_change_constant_full | copy_constant | `copy_constant(new_constant, constant);` |
| folding.c:3464 | decompose_vector_unary_operation | copy_constant | `copy_constant(constant, result);` |
| folding.c:3643 | unary_operation | copy_constant | `copy_constant(constant, result);` |
| folding.c:4266 | do_ignu_min_max | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:4268 | do_ignu_min_max | copy_constant | `copy_constant(constant_2, result);` |
| folding.c:4273 | do_ignu_min_max | copy_constant | `copy_constant(constant_2, result);` |
| folding.c:4275 | do_ignu_min_max | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:4835 | do_fgnu_min_max | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:4837 | do_fgnu_min_max | copy_constant | `copy_constant(constant_2, result);` |
| folding.c:4842 | do_fgnu_min_max | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:4844 | do_fgnu_min_max | copy_constant | `copy_constant(constant_2, result);` |
| folding.c:5479 | do_padd | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:5579 | do_pdiff | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:6015 | convert_upc_threads_constant_to_integer | copy_constant | `copy_constant(tc, ic);` |
| folding.c:6638 | binary_operation | copy_constant | `copy_constant(constant_2, result);` |
| folding.c:6853 | fold_field_selection | copy_constant | `copy_constant(constant_1, result);` |
| folding.c:7158 | constant_glvalue_address_full | copy_constant | `copy_constant(econ, con);` |
| folding.c:7311 | constant_glvalue_address_full | copy_constant | `copy_constant(conaddr1, con);` |
| folding.c:7381 | constant_glvalue_address_full | copy_constant | `copy_constant(conaddr1, con);` |
| folding.c:7418 | constant_glvalue_address_full | copy_constant | `copy_constant(acon, con);` |
| folding.c:7463 | constant_glvalue_address_full | copy_constant | `copy_constant(con, local_con);` |
| folding.c:7619 | constant_prvalue_pointer_full | copy_constant | `copy_constant(var_con, con);` |
| folding.c:7657 | constant_prvalue_pointer_full | copy_constant | `copy_constant(node_constant(expr), con);` |
| folding.c:7672 | constant_prvalue_pointer_full | copy_constant | `copy_constant(node_constant(op1), con);` |
| folding.c:7779 | constant_prvalue_pointer_full | copy_constant | `copy_constant(con, local_con);` |
| folding.c:11878 | fold_gnu_builtin_function_call_if_possible | copy_constant | `copy_constant(con, result);` |
| folding.c:11909 | fold_gnu_builtin_function_call_if_possible | copy_constant | `copy_constant(con, result);` |
| folding.c:11916 | fold_gnu_builtin_function_call_if_possible | copy_constant | `copy_constant(con, fp_con);` |
| folding.c:11965 | fold_gnu_builtin_function_call_if_possible | copy_constant | `copy_constant(con, result);` |
| folding.c:12068 | fold_gnu_builtin_function_call_if_possible | copy_constant | `copy_constant(result, result_con);` |
| folding.c:12104 | copy_constant_for_constexpr_evaluation | copy_constant_full | `(void)copy_constant_full(con, result_con, (CE_DEST_CONSTANT_IS_NOT_ALLOC_IN_IL \| CE_COPYING_FOR_CONSTEXPR_FOLDING));` |
| folding.c:12538 | constant_value_at_address | copy_constant_full | `result_con = copy_constant_full(result_con, (a_constant *)NULL, CE_COPYING_FOR_CONSTEXPR_FOLDING);` |
| folding.c:12625 | fold_object_expr | copy_constant | `copy_constant(pointed_to_con, result_con);` |
| il.c:6696 | alloc_unshared_constant_full | copy_constant_full | `ucp = copy_constant_full(cp, (a_constant *)NULL, source_in_il? CE_NO_OPTIONS : CE_SRC_CONSTANT_IS_NOT_ALLOC_IN_IL);` |
| il.c:6701 | alloc_unshared_constant_full | copy_constant | `copy_constant(cp, ucp);` |
| il.c:6829 | i_copy_constant_full | copy_constant | `copy_constant(old_constant, new_constant);` |
| il.c:6837 | i_copy_constant_full | copy_constant | `copy_constant(old_constant, new_constant);` |
| il.c:6842 | i_copy_constant_full | copy_constant | `copy_constant(old_constant, new_constant);` |
| il.c:6860 | i_copy_constant_full | i_copy_constant_full | `new_aggr_con = i_copy_constant_full(old_aggr_con, (a_constant *)NULL, options_unshared, cblock);` |
| il.c:6869 | i_copy_constant_full | i_copy_constant_full | `new_constant->variant.init_repeat.constant = i_copy_constant_full(old_constant->variant.init_repeat.constant, (a_constant *)NULL, options_unshared, cblock);` |
| il.c:6917 | i_copy_constant_full | i_copy_constant_full | `new_constant->variant.address.variant.constant = i_copy_constant_full(old_constant_pointed_to, (a_constant *)NULL, options, cblock);` |
| il.c:6973 | i_copy_constant_full | i_copy_constant_full | `new_constant->variant.template_param.variant.constant = i_copy_constant_full( old_constant->variant.template_param.variant.constant, (a_constant *)NULL, options, cblock);` |
| il.c:6983 | i_copy_constant_full | i_copy_constant_full | `new_con = i_copy_constant_full(old_list, (a_constant*)NULL, options, cblock);` |
| il.c:7034 | i_copy_constant_full | i_copy_constant_full | `new_constant->variant.template_param.variant.template_ref.con = i_copy_constant_full( old_constant->variant.template_param.variant.template_ref.con, (a_constant *)NULL, options, cblock);` |
| il.c:7044 | i_copy_constant_full | i_copy_constant_full | `new_constant->variant.template_param.variant.bound = i_copy_constant_full( old_constant->variant.template_param.variant.bound, (a_constant_ptr)NULL, options, cblock);` |
| il.c:7071 | i_copy_constant_full | i_copy_constant_full | `rvp->entity.ptr = (char*)i_copy_constant_full( (a_constant*)rvp->entity.ptr, (a_constant *)NULL, options, cblock);` |
| il.c:7147 | copy_constant_full | i_copy_constant_full | `new_constant = i_copy_constant_full(old_constant, new_constant, options, &cblock);` |
| il.c:7160 | copy_unshared_constant | copy_constant_full | `return copy_constant_full(old_constant, (a_constant *)NULL, CE_NO_OPTIONS);` |
| il.c:10056 | alloc_shareable_constant | copy_constant | `copy_constant(cp, scp);` |
| il.c:10122 | shareable_fs_string_constant | copy_constant | `copy_constant(cp, scp);` |
| il.c:17033 | i_copy_dynamic_init | i_copy_constant_full | `new_dip->variant.constant.ptr = i_copy_constant_full(dip->variant.constant.ptr, (a_constant *)NULL, options_unshared, cblock);` |
| il.c:17493 | template_arg_operand_constant | copy_constant | `copy_constant(&opnd->variant.constant, result);` |
| il.c:19505 | cast_copied_template_param_expr | copy_constant | `copy_constant(*alloc_con, constant);` |
| il.c:20040 | copy_template_param_expr_as_rvalue | copy_constant | `copy_constant(fold_con, constant);` |
| il.c:21631 | copy_template_param_expr | copy_constant | `if (alloc_con_1 != NULL) copy_constant(alloc_con_1, constant_1);` |
| il.c:21632 | copy_template_param_expr | copy_constant | `if (alloc_con_2 != NULL) copy_constant(alloc_con_2, constant_2);` |
| il.c:21633 | copy_template_param_expr | copy_constant | `if (alloc_con_3 != NULL) copy_constant(alloc_con_3, constant_3);` |
| il.c:21688 | copy_template_param_expr | copy_constant | `copy_constant(constant_1, constant);` |
| il.c:21707 | copy_template_param_expr | copy_constant | `copy_constant(constant_1, constant);` |
| il.c:21829 | copy_template_param_expr | copy_constant | `copy_constant(cp, constant);` |
| il.c:22812 | copy_constant_for_rescan_if_needed | copy_constant | `copy_constant(*orig_con, caller_con);` |
| il.c:22963 | copy_template_param_con | copy_constant | `if (con_copy != NULL) copy_constant(con_copy, constant);` |
| il.c:23379 | copy_template_param_con | copy_constant | `copy_constant(con, constant);` |
| il.c:23384 | copy_template_param_con | copy_constant | `copy_constant(con, constant);` |
| il.c:23433 | copy_template_param_con | copy_constant | `copy_constant(other_con, constant);` |
| il.c:23453 | copy_template_param_con | copy_constant | `copy_constant(con, constant);` |
| il.c:23464 | copy_template_param_con | copy_constant | `copy_constant(con, constant);` |
| il.c:24199 | i_copy_expr_tree | i_copy_constant_full | `node_constant(expr_copy) = i_copy_constant_full(node_constant(expr), (a_constant *)NULL, subcopy_options, cblock);` |
| il_alloc.c:1097 | move_local_constant_to_il | copy_constant | `copy_constant(*cp, result);` |
| il_alloc.c:1103 | move_local_constant_to_il | copy_constant_full | `result = copy_constant_full(result, (a_constant_ptr)NULL, CE_NO_OPTIONS);` |
| inline.c:1575 | expand_statement_inline | copy_constant_full [stock only] | `init_expr = alloc_node_for_constant( copy_constant_full(dip->variant.constant.ptr, (a_constant *)NULL, CE_DOING_INLINING_OF_FUNCTION_CALL));` |
| interpret.c:16010 | do_constexpr_std_meta_extract | copy_constant_full | `copy_constant_full(cp, ptr_cp, CE_COPYING_FOR_CONSTEXPR_MASTER_EXPR);` |
| interpret.c:16330 | do_constexpr_std_meta_object_of | copy_constant_full | `(void)copy_constant_full(ref_cp, cp, CE_COPYING_FOR_CONSTEXPR_MASTER_EXPR);` |
| interpret.c:19976 | nontype_templ_arg_for_reflection | copy_constant | `copy_constant(con, result);` |
| interpret.c:36101 | copy_interpreter_object_to_constant | copy_constant_full | `(void)copy_constant_full(rt_con, con, CE_COPYING_FOR_CONSTEXPR_MASTER_EXPR);` |
| interpret.c:36922 | interpret_bool_assertion | copy_constant_full | `(void)copy_constant_full(expr_con, result_con, CE_NO_OPTIONS);` |
| interpret.c:37147 | interpret_expr | copy_constant_full | `(void)copy_constant_full(expr_con, result_con, CE_COPYING_FOR_CONSTEXPR_MASTER_EXPR);` |
| interpret.c:37497 | interpret_dynamic_init_full | copy_constant_full | `(void)copy_constant_full(dip->variant.constant.ptr, result_con, CE_COPYING_FOR_CONSTEXPR_MASTER_EXPR);` |
| lexical.c:3276 | a_token_factory::copy_curr_token | copy_constant | `copy_constant(&const_for_curr_token, extra_info.constant);` |
| lexical.c:3292 | a_token_factory::copy_curr_token | copy_constant | `copy_constant(&const_for_curr_token, extra_info.ud_lit.value_con);` |
| lexical.c:3295 | a_token_factory::copy_curr_token | copy_constant | `copy_constant(&const_with_curr_tok_spelling, extra_info.ud_lit.spelling_con);` |
| lexical.c:3307 | a_token_factory::copy_curr_token | copy_constant | `copy_constant(&const_for_curr_token, extra_info.unresolved_ud_lit.value_con);` |
| lexical.c:3310 | a_token_factory::copy_curr_token | copy_constant | `copy_constant(&const_with_curr_tok_spelling, extra_info.unresolved_ud_lit.spelling_con);` |
| lexical.c:3357 | a_token_factory::build_constant | copy_constant | `copy_constant(cp, result->extra_info.constant);` |
| lexical.c:3731 | build_tok_ud_literal | copy_constant | `copy_constant(str_constant, spelling_constant);` |
| lexical.c:4754 | get_token_from_cached_token_rescan_stack | copy_constant | `copy_constant(token->get_constant(), &const_for_curr_token);` |
| lexical.c:4759 | get_token_from_cached_token_rescan_stack | copy_constant | `copy_constant(ud_descr->value_con, &const_for_curr_token);` |
| lexical.c:4760 | get_token_from_cached_token_rescan_stack | copy_constant | `copy_constant(ud_descr->spelling_con, &const_with_curr_tok_spelling);` |
| lexical.c:4778 | get_token_from_cached_token_rescan_stack | copy_constant | `copy_constant(ud_descr->value_con, &const_for_curr_token);` |
| lexical.c:4779 | get_token_from_cached_token_rescan_stack | copy_constant | `copy_constant(ud_descr->spelling_con, &const_with_curr_tok_spelling);` |
| lexical.c:4938 | get_token_from_reusable_cache_stack | copy_constant | `copy_constant(token->get_constant(), &const_for_curr_token);` |
| lexical.c:4949 | get_token_from_reusable_cache_stack | copy_constant | `copy_constant(ud_descr->value_con, &const_for_curr_token);` |
| lexical.c:4950 | get_token_from_reusable_cache_stack | copy_constant | `copy_constant(ud_descr->spelling_con, &const_with_curr_tok_spelling);` |
| lexical.c:30874 | init_name_linkage_constants | copy_constant | `copy_constant(&const_for_curr_token, name_linkage_constants+(int)kind);` |
| lexical.h:699 | a_cached_token_base::a_cached_token_base | copy_constant | `copy_constant(other.extra_info.constant, new_const);` |
| lexical.h:3603 | a_ud_literal_descr::a_ud_literal_descr | copy_constant | `copy_constant(other.value_con, this->value_con);` |
| lexical.h:3604 | a_ud_literal_descr::a_ud_literal_descr | copy_constant | `copy_constant(other.spelling_con, this->spelling_con);` |
| lexical.h:3640 | an_unresolved_ud_literal_descr::an_unresolved_ud_literal_descr | copy_constant | `copy_constant(other.value_con, this->value_con);` |
| lexical.h:3641 | an_unresolved_ud_literal_descr::an_unresolved_ud_literal_descr | copy_constant | `copy_constant(other.spelling_con, this->spelling_con);` |
| lower_c99.c:3774 | lower_c99_complex_aggregate_constant | copy_constant [stock only] | `copy_constant(constant, copy_con);` |
| lower_il.c:4031 | conv_integer_constant_with_overflow_check | copy_constant [stock only] | `copy_constant(new_constant, con);` |
| lower_il.c:4289 | assoc_var_for_constant | copy_constant_full [stock only] | `constant = copy_constant_full(orig_constant, (a_constant*)NULL, CE_UNLINK_SOURCE_DESTRUCTIONS \| CE_TRANSFER_DESTR_ENTITY_DESCR);` |
| lower_il.c:21749 | promote_static_variable_out_of_function | copy_constant_full [stock only] | `variable->initializer.constant = copy_constant_full(lsvip->initializer.constant, (a_constant_ptr)NULL, CE_REPLACE_STRINGS_BY_VARIABLES);` |
| lower_init.c:6220 | lower_ck_dynamic_init | copy_constant_full [stock only] | `(void)copy_constant_full(constant_to_keep, con_ptr, CE_NO_OPTIONS);` |
| lower_init.c:6223 | lower_ck_dynamic_init | copy_constant [stock only] | `copy_constant(constant_to_keep, con_ptr);` |
| lower_init.c:10502 | lower_dynamic_init | copy_constant_full [stock only] | `dip->variant.constant.ptr = copy_constant_full(aggr_con, (a_constant*)NULL, CE_UNLINK_SOURCE_DESTRUCTIONS \| CE_TRANSFER_DESTR_ENTITY_DESCR);` |
| lower_init.c:10971 | lower_dynamic_init | copy_constant_full [stock only] | `temp_var->initializer.constant = copy_constant_full(simple_constant, (a_constant_ptr)NULL, CE_REPLACE_STRINGS_BY_VARIABLES);` |
| lower_init.c:14407 | split_constant_if_repeated | copy_constant [stock only] | `if (first_count == 1) copy_constant(rep_con, first_repeat_con);` |
| lower_init.c:14464 | split_constant_if_repeated | copy_constant [stock only] | `copy_constant(pruned_con, con);` |
| lower_init.c:14466 | split_constant_if_repeated | copy_constant [stock only] | `copy_constant(rep_con, con);` |
| overload.c:26699 | value_initialization | copy_constant | `copy_constant(folded_con, con);` |
| overload.c:28528 | prep_list_initializer | copy_constant_full | `set_dynamic_init_constant(dip, copy_constant_full(constant, (a_constant *)NULL, CE_NO_OPTIONS));` |
| overload.c:29486 | nontype_templ_arg_of_class_type_matches | copy_constant | `copy_constant(&opnd.variant.constant, class_con);` |
| scope_stk.c:1221 | f_assign_string_literal_sequence_number | copy_constant [stock only] | `copy_constant(cp, sltep->constant);` |
| symbol_tbl.c:18054 | find_literal_operator | copy_constant | `copy_constant(&const_for_curr_token, &const_with_curr_tok_spelling);` |
| symbol_tbl.c:18263 | find_literal_operator | copy_constant | `copy_constant(&const_with_curr_tok_spelling, &const_for_curr_token);` |
| symbol_tbl.c:18277 | find_literal_operator | copy_constant | `copy_constant(&const_for_curr_token, &const_with_curr_tok_spelling);` |
| symbol_tbl.c:18286 | find_literal_operator | copy_constant | `copy_constant(&const_with_curr_tok_spelling, &const_for_curr_token);` |
| templates.c:9198 | equiv_nontype_template_param_names | copy_constant | `copy_constant(con2, copy_of_con2);` |
| templates.c:14313 | convert_constant_for_deduction | copy_constant | `copy_constant(orig_cp, new_cp);` |
| templates.c:14372 | matches_template_constant | copy_constant | `copy_constant(temp_constant, new_constant);` |
| templates.c:14533 | matches_template_constant | copy_constant | `copy_constant(tcp, new_templ_constant);` |
| templates.c:16431 | conv_nontype_arg_to_required_type | copy_constant | `copy_constant(orig_constant, constant);` |
| templates.c:45272 | copy_template_params_to_new_list | copy_constant | `copy_constant(old_constant, new_constant);` |

## C. Calls of the functions that hand a constant on (second level): 632 lines

| site | function | kind | statement |
|---|---|---|---|
| attribute.c:2757 | scan_attr_integer_constant_arg | alloc_shareable_constant | `aap->variant.constant = alloc_shareable_constant(constant);` |
| attribute.c:2812 | scan_attr_string_arg | alloc_shareable_constant | `aap->variant.constant = alloc_shareable_constant(&const_for_curr_token);` |
| attribute.c:7259 | substitute_attribute_expr_inner | alloc_node_for_constant | `copy = alloc_node_for_constant(constant);` |
| attribute.c:7462 | copy_of_attributes_with_substitution | alloc_unshared_constant | `(*p_aap)->variant.constant = alloc_unshared_constant(aap->variant.constant);` |
| attribute.c:12099 | apply_abi_tag_attr | alloc_shareable_constant | `aap->variant.constant = alloc_shareable_constant(constant);` |
| class_decl.c:4663 | ensure_inclass_static_member_constant_initializer_is_scanned | move_local_constant_to_il | `var->initializer.constant = move_local_constant_to_il(&constant);` |
| class_decl.c:11243 | add_implicit_coclass_bases | move_local_constant_to_il | `tap->variant.constant = move_local_constant_to_il(&uuidof_con);` |
| class_decl.c:11837 | member_function_redecl_sym_with_template_flag | move_local_constant_to_il | `allocated_cp = move_local_constant_to_il(&cp);` |
| class_decl.c:11842 | member_function_redecl_sym_with_template_flag | alloc_node_for_constant | `subst_requires_clause.constraint = alloc_node_for_constant(allocated_cp);` |
| class_decl.c:18809 | scan_member_constant_for_variable | move_local_constant_to_il | `var->initializer.constant = move_local_constant_to_il(&constant);` |
| class_decl.c:20860 | apply_bit_field_size | alloc_shareable_constant | `field->bit_size_constant = alloc_shareable_constant(size_constant);` |
| class_decl.c:33436 | record_max_member_alignment_if_needed | alloc_shareable_constant | `aap->variant.constant = alloc_shareable_constant(constant);` |
| decl_inits.c:791 | fold_empty_parens_cast_to_aggregate | move_local_constant_to_il | `*init_con = move_local_constant_to_il(&con);` |
| decl_inits.c:1467 | default_nontrivial_init_constant_for_aggr_member | move_local_constant_to_il | `result = move_local_constant_to_il(&class_con);` |
| decl_inits.c:1597 | aggr_init_constant_from_field_initializer | move_local_constant_to_il | `elem_con = move_local_constant_to_il(&folded_value);` |
| decl_inits.c:1822 | try_string_literal_init | alloc_unshared_constant | `*result = alloc_unshared_constant(string_constant);` |
| decl_inits.c:4167 | aggr_init_aggregate_class_with_nontrivial_default_ctor | move_local_constant_to_il | `*init_con = move_local_constant_to_il(&con);` |
| decl_inits.c:6089 | initializer | move_local_constant_to_il | `init_con = move_local_constant_to_il(&constant);` |
| decl_inits.c:6172 | initializer | move_local_constant_to_il | `init_con = move_local_constant_to_il(&constant);` |
| decl_inits.c:6289 | initializer | move_local_constant_to_il | `init_con = move_local_constant_to_il(&folded_con);` |
| decl_inits.c:6294 | initializer | move_local_constant_to_il | `set_dynamic_init_constant(init_dip, move_local_constant_to_il(&folded_con));` |
| decl_inits.c:6391 | initializer | copy_unshared_constant | `vp->initializer.constant = copy_unshared_constant(init_con);` |
| decl_inits.c:6523 | record_struct_binding_expr_for_tuple_element | move_local_constant_to_il | `is->init_con = move_local_constant_to_il(&err_constant);` |
| decl_inits.c:7310 | def_initializer | move_local_constant_to_il | `cp = move_local_constant_to_il(&folded_con);` |
| decl_inits.c:7389 | def_initializer | alloc_unshared_constant | `cp = alloc_unshared_constant(folded_con);` |
| decl_spec.c:2988 | scan_edg_vector_type | move_local_constant_to_il | `size_con = move_local_constant_to_il(&con);` |
| decl_spec.c:6195 | scan_enumerator_list | alloc_unshared_constant | `enum_con = alloc_unshared_constant(constant);` |
| declarator.c:1819 | scan_noexcept_arg | move_local_constant_to_il | `esp->variant.noexcept_arg = move_local_constant_to_il(&noexcept_con);` |
| declarator.c:5182 | array_declarator | alloc_shareable_constant | `il_constant = alloc_shareable_constant(constant);` |
| declarator.c:5193 | array_declarator | alloc_unshared_constant_full | `il_constant = alloc_unshared_constant_full(constant, FALSE, (expr_case\|\|sizeof_case));` |
| declarator.c:5221 | array_declarator | alloc_shareable_constant | `il_constant = alloc_shareable_constant(constant);` |
| decls.c:14661 | linkage_specification | move_local_constant_to_il | `lsbp->name_string = move_local_constant_to_il(&string_constant);` |
| decls.c:15340 | asm_declaration | move_local_constant_to_il | `ap->asm_string = move_local_constant_to_il(&asm_string);` |
| decls.c:15773 | static_assert_declaration | alloc_shareable_constant | `error_string = alloc_shareable_constant(&const_for_curr_token);` |
| decls.c:19416 | get_tuple_element_type | alloc_shareable_constant | `tap->variant.constant = alloc_shareable_constant(n_constant);` |
| expr.c:762 | deduce_placeholder_type | make_node_from_operand | `node = make_node_from_operand(p_operand);` |
| expr.c:804 | arg_matches_auto_template_param | make_constant_operand | `make_constant_operand(constant, &local_operand);` |
| expr.c:2012 | make_property_ref_operand | make_node_from_operand | `result->variant.property_ref.object = make_node_from_operand(operand);` |
| expr.c:2039 | make_event_ref_operand | make_node_from_operand | `result->variant.event_ref.object = make_node_from_operand(operand);` |
| expr.c:2537 | scan_subscript_operator | make_node_from_operand | `op1_node = make_node_from_operand(operand_1);` |
| expr.c:2538 | scan_subscript_operator | make_node_from_operand | `op1_node->next = make_node_from_operand(&operand_2);` |
| expr.c:2582 | scan_subscript_operator | make_node_from_operand | `subsc_expr = make_node_from_operand(subsc_op);` |
| expr.c:2636 | scan_subscript_operator | make_node_from_operand | `an_expr_node_ptr op1_node = make_node_from_operand(operand_1);` |
| expr.c:2856 | scan_integer_pack_init_components | make_constant_operand | `make_constant_operand(arg->variant.constant, operand_of_arg_list_elem(icp));` |
| expr.c:4016 | scan_parenthesized_initializer_expression | make_node_from_operand_for_expr_list | `expr = make_node_from_operand_for_expr_list(&result);` |
| expr.c:4518 | scan_ctor_arguments | extract_constant_from_operand | `extract_constant_from_operand(operand, con);` |
| expr.c:4519 | scan_ctor_arguments | move_local_constant_to_il | `set_dynamic_init_constant(dip, move_local_constant_to_il(&con));` |
| expr.c:4534 | scan_ctor_arguments | make_node_from_operand | `arg_expr_list = make_node_from_operand(operand);` |
| expr.c:4750 | scan_va_list_operand | make_node_from_operand | `node = make_node_from_operand(&operand);` |
| expr.c:4932 | scan_va_start_operator | make_node_from_operand | `node1->next = make_node_from_operand(&operand);` |
| expr.c:5447 | fold_gnu_call_if_possible | make_constant_operand | `make_constant_operand(result, op);` |
| expr.c:5515 | scan_and_process_builtin_launder_arg | make_node_from_operand | `callee = make_node_from_operand(func_op);` |
| expr.c:5516 | scan_and_process_builtin_launder_arg | make_node_from_operand | `callee->next = make_node_from_operand(&arg);` |
| expr.c:5591 | scan_expr_for_builtin_choose_expr | make_node_from_operand | `*p_arg = make_node_from_operand(&operand);` |
| expr.c:5647 | scan_and_process_builtin_choose_expr_args | make_node_from_operand | `node->variant.builtin_choose_expr.operands = make_node_from_operand(&selector_op);` |
| expr.c:5838 | scan_builtin_pseudo_call | make_node_from_operand | `assemble_function_call(operand, &dummy_bound_function_selector, make_node_from_operand(&arg), FALSE, FALSE, FALSE, FALSE, FALSE, &null_source_position, &operand->position, &null_source_position, re...` |
| expr.c:5893 | scan_builtin_pseudo_call | make_node_from_operand | `assemble_function_call(operand, &dummy_bound_function_selector, make_node_from_operand(&arg), FALSE, FALSE, FALSE, FALSE, FALSE, &null_source_position, &operand->position, &null_source_position, re...` |
| expr.c:5909 | scan_builtin_pseudo_call | make_node_from_operand | `backing_expr = make_node_from_operand(result_op);` |
| expr.c:5913 | scan_builtin_pseudo_call | make_constant_operand | `make_constant_operand(result, result_op);` |
| expr.c:5929 | scan_builtin_pseudo_call | make_constant_operand | `make_constant_operand(result, result_op);` |
| expr.c:6831 | adjust_sync_atomic_builtin | make_constant_operand | `make_constant_operand(size_constant, &size_operand);` |
| expr.c:6832 | adjust_sync_atomic_builtin | make_node_from_operand_for_expr_list | `expr_arg = make_node_from_operand_for_expr_list(&size_operand);` |
| expr.c:6902 | adjust_sync_atomic_builtin | make_node_from_operand_for_expr_list | `expr_arg = make_node_from_operand_for_expr_list(operand);` |
| expr.c:6974 | adjust_padding_builtin | make_node_from_operand_for_expr_list | `*arg_list = make_node_from_operand_for_expr_list(operand);` |
| expr.c:7536 | adjust_return_type_to_type_of_first_argument | make_node_from_operand_for_expr_list | `*arg_list = make_node_from_operand_for_expr_list(op1);` |
| expr.c:7815 | turn_mem_func_operand_into_unknown_function | make_constant_operand | `make_constant_operand(uf_con, opnd);` |
| expr.c:9340 | make_field_selection_operand | move_local_constant_to_il | `set_dynamic_init_constant(temp_dip, move_local_constant_to_il(&constant));` |
| expr.c:9344 | make_field_selection_operand | make_constant_operand | `make_constant_operand(constant, result);` |
| expr.c:9731 | box_value_type_operand | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| expr.c:9894 | make_generic_splicer_selection | make_node_from_operand | `an_expr_node *obj = make_node_from_operand(opnd1), *selection;` |
| expr.c:10227 | scan_selection_second_operand | make_node_from_operand | `*splicer = make_node_from_operand(&opnd2);` |
| expr.c:10257 | scan_selection_second_operand | make_node_from_operand | `an_expr_node *node2 = make_node_from_operand(&opnd2);` |
| expr.c:10380 | transfer_arg_operand_for_template_arg | make_constant_operand | `make_constant_operand(tap->variant.constant, operand);` |
| expr.c:11438 | scan_field_selection_operator | make_node_from_operand | `node = make_node_from_operand(operand_1);` |
| expr.c:11482 | scan_field_selection_operator | make_node_from_operand | `node = make_node_from_operand(operand_1);` |
| expr.c:12155 | combine_ptr_to_member_operands | make_node_from_operand | `object_node = make_node_from_operand(opnd1);` |
| expr.c:12156 | combine_ptr_to_member_operands | make_node_from_operand | `pm_node = make_node_from_operand(opnd2);` |
| expr.c:12470 | make_node_from_property_ref_operand | make_node_from_operand | `sub_expr = make_node_from_operand(operand_of_arg_list_elem(alep));` |
| expr.c:12499 | clone_property_ref_operand | clone_operand | `clone_operand(operand, operand_clone, TRUE, &temp_init_used, FALSE);` |
| expr.c:12516 | clone_property_ref_operand | clone_operand | `clone_operand(operand, &temp_operand, TRUE, &dummy_temp_init_used, FALSE);` |
| expr.c:12581 | prepare_property_ref_incr_decr | clone_operand | `clone_operand(operand, get_result_clone, TRUE, &temp_used, TRUE);` |
| expr.c:12601 | prepare_property_ref_incr_decr | make_constant_operand | `make_constant_operand(gen_constant, &gen_operand);` |
| expr.c:12613 | prepare_property_ref_incr_decr | make_constant_operand | `make_constant_operand(gen_constant, &gen_operand);` |
| expr.c:12672 | insert_temporary_initialization | make_node_from_operand | `expr = make_node_from_operand(result);` |
| expr.c:12734 | process_property_ref_incr_decr | make_constant_operand | `make_constant_operand(one_constant, &one_operand);` |
| expr.c:12752 | process_property_ref_incr_decr | clone_operand | `clone_operand(result, &operator_result, TRUE, &temp_used, TRUE);` |
| expr.c:12766 | process_property_ref_incr_decr | make_node_from_operand | `{ an_expr_node_ptr expr = make_node_from_operand(result);` |
| expr.c:12775 | process_property_ref_incr_decr | make_node_from_operand | `expr = make_comma_node(expr, make_node_from_operand(&operator_result));` |
| expr.c:13782 | scan_handle_address_operator | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:13798 | scan_handle_address_operator | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:13882 | scan_address_of_label_expression | make_constant_operand | `make_constant_operand(constant, result);` |
| expr.c:13985 | scan_asm_operand_expression | make_node_from_operand | `expression = make_node_from_operand(&result);` |
| expr.c:14121 | scan_indirection_operator | make_node_from_operand | `node = make_lvalue_operator_node((an_expr_operator_kind)eok_indirect, operand_type, make_node_from_operand(&operand));` |
| expr.c:14491 | make_sizeof_expr | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| expr.c:14795 | scan_sizeof_pack_operator | make_node_from_operand | `expr->variant.sizeof_pack.variant.expr = make_node_from_operand(&operand);` |
| expr.c:14813 | scan_sizeof_pack_operator | make_constant_operand | `make_constant_operand(constant, result);` |
| expr.c:14830 | scan_sizeof_pack_operator | make_constant_operand | `make_constant_operand(constant, &op2);` |
| expr.c:15362 | scan_sizeof_operator | make_constant_operand | `make_constant_operand(constant, result);` |
| expr.c:15443 | scan_sizeof_operator | make_node_from_operand | `constant->variant.template_param.variant.templ_sizeof.expr = make_node_from_operand(&operand);` |
| expr.c:15481 | scan_sizeof_operator | make_constant_operand | `make_constant_operand(constant, result);` |
| expr.c:15748 | scan_alignof_operator | make_node_from_operand | `constant->variant.template_param.variant.templ_sizeof.expr = make_node_from_operand(&operand);` |
| expr.c:15779 | scan_alignof_operator | make_constant_operand | `make_constant_operand(constant, result);` |
| expr.c:15817 | record_position_in_expr_for_rescan | make_node_from_operand | `result = make_node_from_operand(&operand);` |
| expr.c:15984 | scan_offsetof | make_node_from_operand | `args->next = make_node_from_operand(&local_result);` |
| expr.c:16001 | scan_offsetof | make_constant_operand | `make_constant_operand(offset_constant, result);` |
| expr.c:16100 | scan_builtin_addressof | make_node_from_operand | `fold_builtin_operation_if_possible( make_node_from_operand(&operand), addressof_constant, curr_expr_kind_is_one_in_which_const_exprs_are_recorded(), &start_position, &not_a_constant);` |
| expr.c:16108 | scan_builtin_addressof | make_constant_operand | `make_constant_operand(addressof_constant, result);` |
| expr.c:16253 | scan_builtin_operation_arg | make_node_from_operand | `result = make_node_from_operand(&operand);` |
| expr.c:17175 | scan_builtin_has_attribute | make_node_from_operand | `arg1 = make_node_from_operand(&operand);` |
| expr.c:17209 | scan_builtin_has_attribute | alloc_unshared_constant | `cp = alloc_unshared_constant(con);` |
| expr.c:17364 | scan_builtin_bit_cast | make_node_from_operand | `arg1->next = make_node_from_operand(&op2);` |
| expr.c:17549 | scan_builtin_shuffle | alloc_unshared_constant | `intop_constant = alloc_unshared_constant(constant);` |
| expr.c:17566 | scan_builtin_shuffle | make_constant_operand | `make_constant_operand(intop_constant, &intop);` |
| expr.c:17575 | scan_builtin_shuffle | make_node_from_operand | `intop_expr = make_node_from_operand(&intop);` |
| expr.c:17684 | scan_builtin_shuffle | make_node_from_operand | `arg = make_node_from_operand(&op);` |
| expr.c:17717 | scan_builtin_shuffle | make_node_from_operand | `arg = make_node_from_operand(&op);` |
| expr.c:17762 | scan_builtin_shuffle | make_node_from_operand | `arg_list = make_node_from_operand(p_op1);` |
| expr.c:17770 | scan_builtin_shuffle | make_node_from_operand | `arg_list->next = make_node_from_operand(p_op2);` |
| expr.c:17784 | scan_builtin_shuffle | make_node_from_operand | `*p_arg3 = make_node_from_operand(p_op3);` |
| expr.c:17810 | scan_builtin_shuffle | alloc_shareable_constant | `result_type->variant.vector.size_constant = alloc_shareable_constant(size_con);` |
| expr.c:17920 | scan_builtin_convertvector | make_node_from_operand | `src_node = make_node_from_operand(&src_op);` |
| expr.c:18060 | scan_builtin_complex | make_node_from_operand | `node1 = make_node_from_operand(&op1);` |
| expr.c:18071 | scan_builtin_complex | make_node_from_operand | `node2 = make_node_from_operand(&op2);` |
| expr.c:18098 | scan_builtin_complex | make_constant_operand | `make_constant_operand(result_con, result);` |
| expr.c:18618 | scan_decltype_operator | make_constant_operand | `make_constant_operand(cp, &operand);` |
| expr.c:18627 | scan_decltype_operator | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:18867 | scan_type_or_namespace_splicer | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:19477 | scan_typeof_operator | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:20095 | process_cached_generic_selection_arg | make_node_from_operand | `expr_arg = make_node_from_operand(&operand);` |
| expr.c:20183 | scan_c11_generic_selection | make_node_from_operand | `arg_list = make_node_from_operand(&operand);` |
| expr.c:20296 | scan_c11_generic_selection | make_node_from_operand | `*p_end = make_node_from_operand(&operand);` |
| expr.c:20343 | scan_c11_generic_selection | make_constant_operand | `make_constant_operand(node_constant(match_type_arg->next), result);` |
| expr.c:20447 | scan_noexcept_operator | make_node_from_operand | `operand_expr = make_node_from_operand(&operand);` |
| expr.c:20483 | scan_noexcept_operator | make_constant_operand | `make_constant_operand(result_constant, result);` |
| expr.c:20538 | scan_assume_operator | make_node_from_operand | `expr = make_node_from_operand(result);` |
| expr.c:20719 | make_typeid_operand | make_constant_operand | `make_constant_operand(typeid_con, result);` |
| expr.c:20724 | make_typeid_operand | alloc_node_for_constant | `typeid_node = alloc_node_for_constant(typeid_con);` |
| expr.c:21123 | scan_typeid_operator | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| expr.c:21318 | scan_interpolator_operand | make_node_from_operand | `**p_end_interps = make_node_from_operand(&opnd);` |
| expr.c:21649 | scan_reflection_operator | move_local_constant_to_il | `refl_cp->variant.reflection.entity.ptr = (char*)move_local_constant_to_il(&con);` |
| expr.c:21651 | scan_reflection_operator | make_node_from_operand | `node = make_node_from_operand(&opnd);` |
| expr.c:21662 | scan_reflection_operator | move_local_constant_to_il | `refl_cp->variant.reflection.entity.ptr = (char*)move_local_constant_to_il(&con);` |
| expr.c:21691 | scan_reflection_operator | make_constant_operand | `make_constant_operand(refl_cp, result);` |
| expr.c:21962 | scan_uuidof_operator | make_node_from_operand | `uuidof_con->variant.template_param.variant.templ_sizeof.expr = make_node_from_operand(&operand);` |
| expr.c:21973 | scan_uuidof_operator | alloc_node_for_constant | `node = alloc_node_for_constant(uuidof_con);` |
| expr.c:22544 | scan_dynamic_cast_operator | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:22589 | scan_dynamic_cast_operator | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:22728 | scan_extended_integral_constant_expression | extract_constant_from_operand | `extract_constant_from_operand(operand, constant);` |
| expr.c:22828 | scan_intaddr_operator | make_node_from_operand | `expr->variant.builtin_operation.operands = make_node_from_operand(&operand);` |
| expr.c:23551 | scan_cppcx_delegate_initializer | make_node_from_operand_for_expr_list | `function_arg = make_node_from_operand_for_expr_list(function_operand);` |
| expr.c:23553 | scan_cppcx_delegate_initializer | make_node_from_operand_for_expr_list | `first_arg = make_node_from_operand_for_expr_list(object_operand);` |
| expr.c:23560 | scan_cppcx_delegate_initializer | make_node_from_operand_for_expr_list | `callback_context_arg = make_node_from_operand_for_expr_list( callback_context_operand);` |
| expr.c:23564 | scan_cppcx_delegate_initializer | make_node_from_operand_for_expr_list | `weak_reference_arg = make_node_from_operand_for_expr_list( weak_reference_operand);` |
| expr.c:23878 | scan_delegate_initializer | make_node_from_operand_for_expr_list | `arg1 = make_node_from_operand_for_expr_list(function_operand);` |
| expr.c:23881 | scan_delegate_initializer | make_node_from_operand_for_expr_list | `arg1 = make_node_from_operand_for_expr_list(object_operand);` |
| expr.c:24770 | get_new_allocation_size_arg | make_constant_operand | `make_constant_operand(sizeof_constant, &sizeof_operand);` |
| expr.c:24796 | get_new_alignment_arg | make_constant_operand | `make_constant_operand(alignment_con, &alignment_operand);` |
| expr.c:25544 | prep_new_object_init_paren_initializer | make_node_from_operand_for_expr_list | `nps->init_val_node = make_node_from_operand_for_expr_list(&result);` |
| expr.c:25873 | create_gcnew_result_operand | make_constant_operand | `make_constant_operand(cli_array_constant, result);` |
| expr.c:26686 | scan_delete_operator | make_node_from_operand | `ptr_node = make_node_from_operand(&operand);` |
| expr.c:26909 | lvalue_cast | make_node_from_operand | `temp_node = make_lvalue_cast_node(make_node_from_operand(result), type_cast_to, compiler_generated);` |
| expr.c:27804 | check_user_defined_conversions_for_cast | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| expr.c:28174 | bound_function_in_cast | make_node_from_operand | `func_ptr_node = make_node_from_operand(operand);` |
| expr.c:28178 | bound_function_in_cast | make_node_from_operand | `object_node = make_node_from_operand(bound_function_selector);` |
| expr.c:28215 | bound_function_in_cast | make_node_from_operand | `object_node = make_node_from_operand(bound_function_selector);` |
| expr.c:28216 | bound_function_in_cast | make_node_from_operand | `pm_node = make_node_from_operand(operand);` |
| expr.c:29521 | process_runtime_checked_safe_cast | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| expr.c:29919 | make_zero_operand | make_constant_operand | `make_constant_operand(zero, opnd);` |
| expr.c:30007 | scan_complex_projection | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:30237 | scan_gnu_statement_expression | make_constant_operand | `make_constant_operand(con, result);` |
| expr.c:30397 | scan_compound_literal | make_constant_operand | `make_constant_operand(literal_con, result);` |
| expr.c:30704 | scan_cast_or_expr | make_node_from_operand | `an_expr_node_ptr orig_expr = make_node_from_operand(result);` |
| expr.c:31418 | scan_functional_notation_type_conversion | make_constant_operand | `make_constant_operand(folded_con, result);` |
| expr.c:31668 | scan_functional_notation_type_conversion | make_constant_operand | `make_constant_operand(refl_con, result);` |
| expr.c:33570 | process_spaceship_operator | make_node_from_operand | `op1_node = make_node_from_operand(opnd1);` |
| expr.c:33571 | process_spaceship_operator | make_node_from_operand | `op2_node = make_node_from_operand(opnd2);` |
| expr.c:34208 | make_eq_comparison | make_node_from_operand | `result_expr = make_node_from_operand(&result);` |
| expr.c:34260 | set_variable_initializer | make_node_from_operand | `dip->variant.expression = make_node_from_operand(&local_operand);` |
| expr.c:34382 | make_spaceship_cmp_variable | clone_operand | `clone_operand(&opnd1, &opnd1_c, TRUE, &temp_used, TRUE);` |
| expr.c:34384 | make_spaceship_cmp_variable | clone_operand | `clone_operand(&opnd2, &opnd2_c, TRUE, &temp_used, TRUE);` |
| expr.c:34395 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(strong_ordering_less, &opnd1_c);` |
| expr.c:34396 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(strong_ordering_greater, &opnd2_c);` |
| expr.c:34399 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(weak_ordering_less, &opnd1_c);` |
| expr.c:34400 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(weak_ordering_greater, &opnd2_c);` |
| expr.c:34407 | make_spaceship_cmp_variable | clone_operand | `clone_operand(&opnd1, &opnd1_c, TRUE, &temp_used, TRUE);` |
| expr.c:34409 | make_spaceship_cmp_variable | clone_operand | `clone_operand(&opnd2, &opnd2_c, TRUE, &temp_used, TRUE);` |
| expr.c:34416 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(partial_ordering_greater, &opnd1_c);` |
| expr.c:34417 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(partial_ordering_unordered, &result);` |
| expr.c:34424 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(partial_ordering_less, &opnd1_c);` |
| expr.c:34445 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(strong_ordering_equal, &opnd1);` |
| expr.c:34448 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(weak_ordering_equivalent, &opnd1);` |
| expr.c:34451 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(partial_ordering_equivalent, &opnd1);` |
| expr.c:34454 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(strong_equality_equal, &opnd1);` |
| expr.c:34455 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(strong_equality_nonequal, &ne_result);` |
| expr.c:34458 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(weak_equality_equivalent, &opnd1);` |
| expr.c:34459 | make_spaceship_cmp_variable | make_constant_operand | `make_constant_operand(weak_equality_nonequivalent, &ne_result);` |
| expr.c:34484 | make_spaceship_cmp_variable | make_node_from_operand | `*p_ne_expr = make_node_from_operand(&result);` |
| expr.c:34757 | make_defaulted_final_spaceship_return | make_constant_operand | `make_constant_operand(result_con, &result);` |
| expr.c:34785 | make_defaulted_final_spaceship_return | make_node_from_operand | `return_stmt->expr = wrap_up_full_expression( make_node_from_operand(&result));` |
| expr.c:34827 | make_synthesized_rel_op | make_node_from_operand | `result_expr = make_node_from_operand(&result);` |
| expr.c:35761 | scan_logical_operator | make_node_from_operand | `result->variant.constant.expr = make_node_from_operand(&temp_operand);` |
| expr.c:35907 | process_boolean_attribute_expression | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:35983 | scan_expr_for_attribute | make_node_from_operand | `result = make_node_from_operand(&operand);` |
| expr.c:36035 | convert_predicate_in_instance | make_node_from_operand | `result = make_node_from_operand(&operand);` |
| expr.c:36077 | scan_annotation_value | extract_constant_from_operand | `extract_constant_from_operand(&operand, cp);` |
| expr.c:36118 | adjust_void_operand_for_microsoft_void_vs_scalar_conditional | alloc_node_for_constant | `zero_node = alloc_node_for_constant(zero_constant);` |
| expr.c:36119 | adjust_void_operand_for_microsoft_void_vs_scalar_conditional | make_node_from_operand | `void_node = make_node_from_operand(operand);` |
| expr.c:36329 | scan_conditional_operator | clone_operand | `clone_operand(operand_1, &operand_2, vars_can_change, &temp_init_used, TRUE);` |
| expr.c:37301 | make_declval_opnd | make_constant_operand | `make_constant_operand(cp, opnd);` |
| expr.c:37509 | process_microsoft_null_pointer_constant_bug | make_constant_operand | `make_constant_operand(node_constant(expr), operand);` |
| expr.c:38862 | scan_throw_operator | make_node_from_operand | `node = make_node_from_operand(&operand);` |
| expr.c:39250 | determine_get_call_for_tuple_like_binding | make_constant_operand | `make_constant_operand(i_con, &i_opnd);` |
| expr.c:39256 | determine_get_call_for_tuple_like_binding | make_constant_operand | `make_constant_operand(i_con, &tap_opnd->operand);` |
| expr.c:39311 | determine_get_call_for_tuple_like_binding | make_constant_operand | `make_constant_operand(i_con, &tap_opnd->operand);` |
| expr.c:39453 | record_init_for_array_struct_binding | make_node_from_operand | `dip->variant.bitwise_copy.source = make_node_from_operand(&operand);` |
| expr.c:39456 | record_init_for_array_struct_binding | make_node_from_operand | `an_expr_node_ptr array_arg = make_node_from_operand(&operand);` |
| expr.c:39512 | record_struct_binding_expr_for_array_element | alloc_node_for_constant | `n_node = alloc_node_for_constant(alloc_shareable_constant(n_constant));` |
| expr.c:39512 | record_struct_binding_expr_for_array_element | alloc_shareable_constant | `n_node = alloc_node_for_constant(alloc_shareable_constant(n_constant));` |
| expr.c:39577 | record_struct_binding_expr_for_field | make_node_from_operand | `binding->initializer.bound_expr = make_node_from_operand(&result_opnd);` |
| expr.c:41279 | scan_identifier | alloc_node_for_constant | `an_expr_node_ptr ref_expr = alloc_node_for_constant(ref_con);` |
| expr.c:41974 | scan_identifier | make_constant_operand | `make_constant_operand(con, result);` |
| expr.c:42210 | scan_expr_splicer | make_node_from_operand | `an_expr_node *refl = make_node_from_operand(&opnd), *splice = make_operator_node( eok_splice, type_of_unknown_templ_param_nontype, refl);` |
| expr.c:42241 | scan_expr_splicer | make_constant_operand | `make_constant_operand(con, result);` |
| expr.c:42256 | scan_expr_splicer | make_constant_operand | `make_constant_operand(node_constant(node), result);` |
| expr.c:43005 | make_function_name_operand | make_string_constant_operand | `make_string_constant_operand(&const_for_curr_token, result);` |
| expr.c:43014 | make_function_name_operand | alloc_unshared_constant | `name_string = alloc_unshared_constant(&const_for_curr_token);` |
| expr.c:43246 | scan_microsoft_xprefix_operator | make_string_constant_operand | `make_string_constant_operand(&const_for_curr_token, result);` |
| expr.c:43341 | mark_operand_as_gnu_extension | alloc_node_for_constant_operand | `expr = alloc_node_for_constant_operand(op);` |
| expr.c:43581 | make_initializer_for_lambda | make_node_from_operand | `dip->variant.expression = make_node_from_operand(&operand);` |
| expr.c:43909 | scan_compound_requirement | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:44002 | scan_simple_requirement | make_node_from_operand | `result = make_node_from_operand(&operand);` |
| expr.c:44625 | scan_pack_index_type_specifier | make_constant_operand | `make_constant_operand(index_constant, &index_operand);` |
| expr.c:44626 | scan_pack_index_type_specifier | make_node_from_operand | `index_expr = make_node_from_operand(&index_operand);` |
| expr.c:44851 | scan_pack_index_expr | make_node_from_operand | `expr->variant.pack_index.expr = make_node_from_operand(&id_operand);` |
| expr.c:44852 | scan_pack_index_expr | make_constant_operand | `make_constant_operand(index_constant, &index_operand);` |
| expr.c:44853 | scan_pack_index_expr | make_node_from_operand | `index_expr = make_node_from_operand(&index_operand);` |
| expr.c:44986 | matches_std_string_literal_operator_template | make_constant_operand | `make_constant_operand(&const_with_curr_tok_spelling, &arg_op);` |
| expr.c:44993 | matches_std_string_literal_operator_template | move_local_constant_to_il | `tap->variant.constant = move_local_constant_to_il(&class_con);` |
| expr.c:44994 | matches_std_string_literal_operator_template | make_constant_operand | `make_constant_operand(&const_with_curr_tok_spelling, &arg_op);` |
| expr.c:44995 | matches_std_string_literal_operator_template | make_node_from_operand | `tap->variant.constant->expr = make_node_from_operand(&arg_op);` |
| expr.c:45231 | make_implicit_operands_for_literal_operator_call | make_constant_operand | `make_constant_operand(&const_for_curr_token, operand);` |
| expr.c:45873 | scan_expr_full | make_constant_operand | `make_constant_operand(&const_for_curr_token, &local_result);` |
| expr.c:45893 | scan_expr_full | make_string_constant_operand | `make_string_constant_operand(&const_for_curr_token, &local_result);` |
| expr.c:45964 | scan_expr_full | make_constant_operand | `make_constant_operand(&const_for_curr_token, &local_result);` |
| expr.c:47076 | scan_expr_full | make_constant_operand | `make_constant_operand(cp, result);` |
| expr.c:47223 | scan_integer_expression | make_node_from_operand | `expression = make_node_from_operand(&result);` |
| expr.c:47407 | scan_typed_expression | make_node_from_operand | `expression = make_node_from_operand(&result);` |
| expr.c:47483 | process_converted_constant_expression | make_template_param_constant_from_operand | `make_template_param_constant_from_operand(operand, result_con, dest_type);` |
| expr.c:47505 | process_converted_constant_expression | make_template_param_constant_from_operand | `make_template_param_constant_from_operand(operand, result_con, dest_type);` |
| expr.c:47597 | process_converted_constant_expression | extract_constant_from_operand | `extract_constant_from_operand(operand, result_con);` |
| expr.c:47642 | scan_bool_constant_expression | extract_constant_from_operand | `extract_constant_from_operand(&result, constant);` |
| expr.c:47650 | scan_bool_constant_expression | make_node_from_operand | `expr = make_node_from_operand(&result);` |
| expr.c:47826 | scan_array_designator_value | move_local_constant_to_il | `*idx = move_local_constant_to_il(&constant);` |
| expr.c:48946 | convert_generic_aggr_init_element | alloc_unshared_constant | `cp = alloc_unshared_constant(&operand->variant.constant);` |
| expr.c:48948 | convert_generic_aggr_init_element | make_node_from_operand | `an_expr_node_ptr expr = make_node_from_operand(operand);` |
| expr.c:49360 | set_iterator_variable_initializer | make_node_from_operand | `assign_expr = make_node_from_operand(&assign_operand);` |
| expr.c:49490 | add_await_to_operand | make_node_from_operand | `node->variant.await_info.operand = copy_expr_tree(make_node_from_operand(operand), CE_NO_OPTIONS);` |
| expr.c:49548 | add_await_to_operand | clone_operand | `clone_operand(&orig_operand, &resume_operand, TRUE, &temp_init_used, TRUE);` |
| expr.c:49563 | add_await_to_operand | clone_operand | `clone_operand(&orig_operand, &suspend_operand, TRUE, &temp_init_used, TRUE);` |
| expr.c:49586 | add_await_to_operand | make_node_from_operand | `node->variant.await_info.ready_resume_suspend = make_node_from_operand(&ready_call);` |
| expr.c:49591 | add_await_to_operand | make_node_from_operand | `resume_expr = make_node_from_operand(&resume_call);` |
| expr.c:49601 | add_await_to_operand | make_node_from_operand | `node->variant.await_info.ready_resume_suspend->next = make_node_from_operand(&resume_call);` |
| expr.c:49604 | add_await_to_operand | make_node_from_operand | `node->variant.await_info.ready_resume_suspend->next->next = make_node_from_operand(&suspend_call);` |
| expr.c:49754 | generate_enhanced_for_ne_and_incr_expressions | make_node_from_operand | `*ne_call_expr = make_node_from_operand(&operand);` |
| expr.c:49808 | generate_enhanced_for_ne_and_incr_expressions | make_node_from_operand | `*incr_call_expr = make_node_from_operand(&operand);` |
| expr.c:49952 | fill_in_range_based_for_loop_constructs | make_node_from_operand | `expr = add_indirection_to_node(make_node_from_operand(&operand1));` |
| expr.c:50050 | fill_in_for_each_loop_constructs | make_node_from_operand | `expr = add_indirection_to_node(make_node_from_operand(&operand1));` |
| expr.c:50511 | check_for_each_cli_collection_pattern | make_node_from_operand | `movenext_call_expr = make_node_from_operand(&movenext_call_operand);` |
| expr.c:50726 | check_for_each_cli_array_pattern | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:50966 | check_for_each_array_pattern | make_constant_operand | `make_constant_operand(size_constant, &size_operand);` |
| expr.c:51450 | scan_for_each_expression | make_node_from_operand | `expr = make_node_from_operand(&result);` |
| expr.c:51657 | check_range_based_for_array_case | make_constant_operand | `make_constant_operand(size_constant, &elem_size_operand);` |
| expr.c:51666 | check_range_based_for_array_case | make_constant_operand | `make_constant_operand(size_constant, &size_operand);` |
| expr.c:52037 | make_reflection_range_iterator | make_node_from_operand | `expr = add_indirection_to_node(make_node_from_operand(&operand1));` |
| expr.c:52357 | expansion_initializer_element_node | make_node_from_operand_for_expr_list | `node = make_node_from_operand_for_expr_list(operand);` |
| expr.c:52720 | make_destructuring_field_element_expr | make_node_from_operand | `binding->initializer.bound_expr = make_node_from_operand(&result_opnd);` |
| expr.c:52724 | make_destructuring_field_element_expr | make_node_from_operand | `result = make_node_from_operand(&result_opnd);` |
| expr.c:52749 | make_destructuring_array_element_expr | alloc_node_for_constant | `n_node = alloc_node_for_constant(alloc_shareable_constant(n_constant));` |
| expr.c:52749 | make_destructuring_array_element_expr | alloc_shareable_constant | `n_node = alloc_node_for_constant(alloc_shareable_constant(n_constant));` |
| expr.c:52775 | make_destructuring_array_element_expr | make_node_from_operand | `result_expr = make_node_from_operand(&binding_operand);` |
| expr.c:52979 | call_via_reflections | make_constant_operand | `make_constant_operand((a_constant*)rv.entity.ptr, opnd);` |
| expr.c:53083 | build_info_vector_construction | make_constant_operand | `make_constant_operand(begin_con, operand_of_arg_list_elem(*p_arg));` |
| expr.c:53086 | build_info_vector_construction | make_constant_operand | `make_constant_operand(end_con, operand_of_arg_list_elem(*p_arg));` |
| expr.c:53097 | build_info_vector_construction | make_node_from_operand | `node = make_node_from_operand(&call);` |
| expr.c:53229 | scan_default_arg_expr | make_node_from_operand | `node = make_node_from_operand(&result);` |
| expr.c:53288 | prep_default_arg_expr | make_constant_operand | `make_constant_operand(con, &operand);` |
| expr.c:53299 | prep_default_arg_expr | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:53764 | make_coroutine_result_expression | make_node_from_operand | `void_expr = make_node_from_operand(operand);` |
| expr.c:53774 | make_coroutine_result_expression | make_node_from_operand | `result = make_node_from_operand(&call_operand);` |
| expr.c:53986 | scan_return_expression | make_node_from_operand | `expression = make_node_from_operand(&result);` |
| expr.c:54015 | scan_return_expression | make_node_from_operand | `expression = make_node_from_operand(&result);` |
| expr.c:54076 | scan_return_expression | make_node_from_operand | `expression = make_node_from_operand(&result);` |
| expr.c:54278 | scan_pp_expression | extract_constant_from_operand | `extract_constant_from_operand(&result, constant);` |
| expr.c:54382 | scan_integral_constant_expression_full | extract_constant_from_operand | `extract_constant_from_operand(&result, constant);` |
| expr.c:54591 | scan_nonconstant_dimension_expression | make_node_from_operand | `*expression = make_node_from_operand(&result);` |
| expr.c:54612 | scan_nonconstant_dimension_expression | alloc_node_for_constant_operand | `*expression = alloc_node_for_constant_operand(&result);` |
| expr.c:54632 | scan_nonconstant_dimension_expression | alloc_node_for_constant_operand | `*expression = alloc_node_for_constant_operand(&result);` |
| expr.c:54724 | extract_constant_from_operand_with_fs_fixup | extract_constant_from_operand | `extract_constant_from_operand(operand, constant);` |
| expr.c:54821 | prep_nontype_template_argument_initializer | make_template_param_constant_from_operand | `make_template_param_constant_from_operand(operand, constant, (a_type_ptr)NULL);` |
| expr.c:54824 | prep_nontype_template_argument_initializer | extract_constant_from_operand | `extract_constant_from_operand(operand, constant);` |
| expr.c:54838 | prep_nontype_template_argument_initializer | extract_constant_from_operand | `extract_constant_from_operand(operand, constant);` |
| expr.c:54921 | prep_nontype_template_argument_initializer | make_constant_operand | `make_constant_operand(constant, operand);` |
| expr.c:55135 | scan_template_argument_constant_expression | extract_constant_from_operand_with_fs_fixup | `extract_constant_from_operand_with_fs_fixup(&result, constant);` |
| expr.c:55143 | scan_template_argument_constant_expression | extract_constant_from_operand_with_fs_fixup | `extract_constant_from_operand_with_fs_fixup(&result, constant);` |
| expr.c:55252 | scan_template_argument_constant_expression | extract_constant_from_operand | `extract_constant_from_operand(&result, constant);` |
| expr.c:55544 | scan_requires_clause | make_node_from_operand | `rcp->constraint = make_node_from_operand(&opnd);` |
| expr.c:55594 | scan_concept_expression | make_node_from_operand | `result_node = make_node_from_operand(&opnd);` |
| expr.c:56806 | rescan_expr_with_substitution_internal | make_constant_operand | `make_constant_operand(node_constant(expr), result);` |
| expr.c:57197 | rescan_expr_with_substitution_internal | make_constant_operand | `make_constant_operand(con, result);` |
| expr.c:57246 | rescan_expr_with_substitution | make_node_from_operand | `expr = make_node_from_operand(&result);` |
| expr.c:57262 | rescan_expr_with_substitution | make_node_from_operand | `expr = make_node_from_operand(&result);` |
| expr.c:57329 | rescan_expr_with_substitution | extract_constant_from_operand | `extract_constant_from_operand(&result, constant);` |
| expr.c:57332 | rescan_expr_with_substitution | make_node_from_operand | `expr = make_node_from_operand(&result);` |
| expr.c:57334 | rescan_expr_with_substitution | make_node_from_operand | `expr = make_node_from_operand(&result);` |
| expr.c:57340 | rescan_expr_with_substitution | make_node_from_operand | `expr = make_node_from_operand(&result);` |
| expr.c:57592 | scan_constant_initializer_expression | extract_constant_from_operand | `extract_constant_from_operand(&result, constant);` |
| expr.c:57603 | scan_constant_initializer_expression | extract_constant_from_operand | `extract_constant_from_operand(&result, constant);` |
| expr.c:57714 | scan_array_mem_initializer | make_node_from_operand | `cip->source_expr = make_node_from_operand(&operand);` |
| expr.c:57722 | scan_array_mem_initializer | make_node_from_operand | `an_expr_node_ptr expr = make_node_from_operand(&operand);` |
| expr.c:57770 | prep_generated_arg_expr | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:58286 | scan_case_label_constant | alloc_node_for_constant | `case_con->expr = alloc_node_for_constant(orig_constant);` |
| expr.c:58323 | scan_case_label_constant | move_local_constant_to_il | `constant_ptr = move_local_constant_to_il(&constant);` |
| expr.c:58372 | scan_boolean_controlling_expression | make_node_from_operand | `expr = make_node_from_operand(&result);` |
| expr.c:58499 | scan_upc_forall_affinity | make_node_from_operand | `node = make_node_from_operand(&operand);` |
| expr.c:58554 | make_condition_value_expression | make_node_from_operand | `expr = make_node_from_operand(&operand);` |
| expr.c:60092 | scan_custom_ms_attribute_named_arg | make_node_from_operand | `expression = make_node_from_operand(&operand);` |
| expr.c:60647 | assemble_fold_expression_operand | make_constant_operand | `make_constant_operand(con, result);` |
| expr.c:60651 | assemble_fold_expression_operand | make_constant_operand | `make_constant_operand(con, result);` |
| expr.c:60656 | assemble_fold_expression_operand | make_constant_operand | `make_constant_operand(con, result);` |
| exprutil.c:937 | arg_operand_for_constant | make_constant_operand | `make_constant_operand(cp, &aop->operand);` |
| exprutil.c:4280 | clone_operand | clone_operand | `clone_operand(operand_of_arg_list_elem(alep), operand_of_arg_list_elem(alep_clone), vars_can_change, &local_temp_init_used, TRUE);` |
| exprutil.c:4982 | make_operand_from_copied_expr | make_constant_operand | `make_constant_operand(node_constant(copy), operand);` |
| exprutil.c:5096 | make_rescan_operand_full | make_constant_operand | `make_constant_operand(cp, operand);` |
| exprutil.c:6086 | rescan_init_component | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:6138 | alloc_node_for_constant_operand | alloc_node_for_constant | `node = alloc_node_for_constant(con);` |
| exprutil.c:6212 | rewrite_captured_variable_access | make_node_from_operand | `sel_expr = make_node_from_operand(&sel_opnd);` |
| exprutil.c:6261 | extract_node_from_operand | alloc_node_for_constant_operand | `node = alloc_node_for_constant_operand(operand);` |
| exprutil.c:6395 | record_rescan_info_for_node | make_node_from_operand | `result = make_node_from_operand(&operand);` |
| exprutil.c:6417 | make_node_from_operand_for_expr_list | make_node_from_operand | `an_expr_node_ptr expr = make_node_from_operand(operand);` |
| exprutil.c:6435 | full_expr_from_operand | make_node_from_operand | `result = make_node_from_operand(opnd);` |
| exprutil.c:6573 | force_operand_to_constant_if_possible_full | make_constant_operand | `make_constant_operand(con, operand);` |
| exprutil.c:6583 | force_operand_to_constant_if_possible_full | make_constant_operand | `make_constant_operand(conaddr, operand);` |
| exprutil.c:6622 | expr_interpret_expression_operand | make_constant_operand | `make_constant_operand(constant, operand);` |
| exprutil.c:6881 | make_template_param_constant_from_operand | make_node_from_operand | `node = make_node_from_operand(operand);` |
| exprutil.c:6918 | extract_constant_from_operand | alloc_shareable_constant | `a_constant_ptr shared_constant = alloc_shareable_constant(&operand->variant.constant);` |
| exprutil.c:6919 | extract_constant_from_operand | alloc_node_for_constant | `an_expr_node_ptr expr = alloc_node_for_constant(shared_constant);` |
| exprutil.c:6950 | extract_constant_from_operand | make_template_param_constant_from_operand | `make_template_param_constant_from_operand(operand, constant, (a_type_ptr)NULL);` |
| exprutil.c:7306 | expr_fold_constexpr_call | make_constant_operand | `make_constant_operand(result_con, result);` |
| exprutil.c:7327 | expr_fold_constexpr_call | move_local_constant_to_il | `set_dynamic_init_constant(temp_dip, move_local_constant_to_il(&result_con));` |
| exprutil.c:7354 | expr_fold_constexpr_call | make_constant_operand | `make_constant_operand(result_con, result);` |
| exprutil.c:8319 | make_constant_operand | copy_constant_for_operand | `copy_constant_for_operand(constant, &operand->variant.constant);` |
| exprutil.c:8706 | make_template_param_object_variable_operand | make_node_from_operand | `(void)make_node_from_operand(operand);` |
| exprutil.c:8722 | make_sym_constant_operand | copy_constant_for_operand | `copy_constant_for_operand(con_ptr, &constant);` |
| exprutil.c:8735 | make_sym_constant_operand | alloc_node_for_constant | `an_expr_node_ptr expr = alloc_node_for_constant(&constant);` |
| exprutil.c:8749 | make_sym_constant_operand | make_constant_operand | `make_constant_operand(&constant, operand);` |
| exprutil.c:8771 | make_string_constant_operand | make_constant_operand | `make_constant_operand(constant, operand);` |
| exprutil.c:8967 | make_template_param_expr_constant_operand | make_template_param_constant_from_operand | `make_template_param_constant_from_operand(operand, con, (a_type_ptr)NULL);` |
| exprutil.c:8969 | make_template_param_expr_constant_operand | make_constant_operand | `make_constant_operand(con, operand);` |
| exprutil.c:9708 | convert_expr_to_handle_to_cli_string | alloc_node_for_constant | `cli_string_node = alloc_node_for_constant(string_constant);` |
| exprutil.c:9793 | convert_operand_to_handle_to_cli_string | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:9801 | convert_operand_to_handle_to_cli_string | make_constant_operand | `make_constant_operand(string_constant, operand);` |
| exprutil.c:10106 | cast_node | alloc_shareable_constant | `node_constant(node) = alloc_shareable_constant(local_con);` |
| exprutil.c:10172 | prep_generic_template_argument_list | extract_constant_from_operand_with_fs_fixup | `extract_constant_from_operand_with_fs_fixup(operand, constant);` |
| exprutil.c:10272 | make_unknown_dependent_function_operand | make_constant_operand | `make_constant_operand(con, operand);` |
| exprutil.c:10489 | make_node_from_void_expression_operand | make_node_from_operand | `an_expr_node_ptr node = make_node_from_operand(operand);` |
| exprutil.c:10612 | cast_operand_full | make_node_from_operand | `node = make_node_from_operand(operand);` |
| exprutil.c:10701 | cast_operand_full | make_node_from_operand | `node = make_node_from_operand(operand);` |
| exprutil.c:10768 | cast_operand_full | make_node_from_operand | `local_con->expr = make_node_from_operand(operand);` |
| exprutil.c:10802 | cast_operand_full | make_constant_operand | `make_constant_operand(local_con, operand);` |
| exprutil.c:10973 | base_class_cast_operand | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:11024 | base_class_cast_operand | make_node_from_operand | `node = make_node_from_operand(operand);` |
| exprutil.c:11036 | base_class_cast_operand | make_constant_operand | `make_constant_operand(temp_con, operand);` |
| exprutil.c:11090 | adjust_glvalue_type | make_node_from_operand | `an_expr_node_ptr expr = make_node_from_operand(operand);` |
| exprutil.c:11285 | cast_operand_for_reference_cast | make_node_from_operand | `an_expr_node_ptr expr = make_node_from_operand(operand);` |
| exprutil.c:11314 | cast_operand_for_reference_cast | make_node_from_operand | `an_expr_node_ptr expr = make_node_from_operand(operand);` |
| exprutil.c:11360 | adjust_class_prvalue_type | make_node_from_operand | `node = make_node_from_operand(operand);` |
| exprutil.c:11844 | build_unary_result_operand | make_node_from_operand | `node = make_node_from_operand(operand);` |
| exprutil.c:11876 | build_binary_result_operand_full | make_node_from_operand | `node = make_node_from_operand(operand_1);` |
| exprutil.c:11878 | build_binary_result_operand_full | make_node_from_operand | `node->next = make_node_from_operand(operand_2);` |
| exprutil.c:11940 | build_question_result_operand | make_node_from_operand | `expr = make_node_from_operand(operand_1);` |
| exprutil.c:11951 | build_question_result_operand | make_node_from_operand | `expr->variant.operation.operands->next = make_node_from_operand(operand_2);` |
| exprutil.c:11953 | build_question_result_operand | make_node_from_operand | `expr->variant.operation.operands->next->next = make_node_from_operand(operand_3);` |
| exprutil.c:12389 | make_nan_operand | make_constant_operand | `make_constant_operand(nan_constant, result);` |
| exprutil.c:12413 | make_infinity_operand | make_constant_operand | `make_constant_operand(infinity_constant, result);` |
| exprutil.c:12455 | make_imaginary_unit_operand | make_constant_operand | `make_constant_operand(imaginary_unit, result);` |
| exprutil.c:12644 | determine_imaginary_operation_type | make_node_from_operand | `{ an_expr_node_ptr node2 = make_node_from_operand(operand_2);` |
| exprutil.c:12647 | determine_imaginary_operation_type | alloc_node_for_constant | `node2 = make_comma_node(node2, alloc_node_for_constant(con));` |
| exprutil.c:12790 | make_vector_fill_operand | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:13929 | change_template_param_constant_operand_to_lvalue | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:13973 | conv_nonreal_member_constant_expr_to_lvalue | alloc_node_for_constant | `an_expr_node_ptr new_expr = alloc_node_for_constant(con);` |
| exprutil.c:16248 | prep_generic_operand_full | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:16382 | generic_cast_operand | make_node_from_operand_for_expr_list | `opexpr = make_node_from_operand_for_expr_list(operand);` |
| exprutil.c:16384 | generic_cast_operand | make_node_from_operand | `opexpr = make_node_from_operand(operand);` |
| exprutil.c:16542 | prep_generic_argument | make_constant_operand | `make_constant_operand(des_con, operand_of_arg_list_elem(arg));` |
| exprutil.c:16705 | make_expr_from_argument | make_node_from_operand_for_expr_list | `expr = make_node_from_operand_for_expr_list(operand_of_arg_list_elem(arg));` |
| exprutil.c:16854 | template_multi_subscript_operation | make_node_from_operand | `op_1_expr = make_node_from_operand(operand_1);` |
| exprutil.c:16951 | do_unary_operation | make_constant_operand | `make_constant_operand(result_constant, result);` |
| exprutil.c:17199 | do_class_rvalue_question_optimization | make_node_from_operand | `expr = make_node_from_operand(result);` |
| exprutil.c:17612 | add_reference_indirection | make_node_from_operand | `node = make_node_from_operand(result);` |
| exprutil.c:18066 | var_constant_value_full | alloc_shareable_constant | `new_con = alloc_shareable_constant(con_val);` |
| exprutil.c:18121 | enable_if_cond_is_true_constant | move_local_constant_to_il | `il_cp = move_local_constant_to_il(&cp);` |
| exprutil.c:18122 | enable_if_cond_is_true_constant | alloc_node_for_constant | `aap->variant.expr = alloc_node_for_constant(il_cp);` |
| exprutil.c:18307 | make_ptr_to_member_constant_operand | make_constant_operand | `make_constant_operand(constant, result);` |
| exprutil.c:18670 | alloc_expr_ctor_dynamic_init | move_local_constant_to_il | `set_dynamic_init_constant(dip, move_local_constant_to_il(&folded_con));` |
| exprutil.c:19918 | func_call_expr | make_node_from_operand | `call_node = make_node_from_operand(&opnd);` |
| exprutil.c:20239 | assemble_function_call | make_node_from_operand | `function_node = make_node_from_operand(function_operand);` |
| exprutil.c:20365 | assemble_function_call | alloc_shareable_constant | `set_dynamic_init_constant( temp_dip, alloc_shareable_constant(&opnd->variant.constant));` |
| exprutil.c:20368 | assemble_function_call | make_node_from_operand | `implicit_this_argument = make_node_from_operand(bound_function_selector);` |
| exprutil.c:20464 | make_call_assignment_statement | make_node_from_operand | `node = make_node_from_operand(&folded_call);` |
| exprutil.c:21121 | take_address_of_or_reference_to_lvalue | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:21207 | take_address_of_or_reference_to_lvalue | make_constant_operand | `make_constant_operand(conaddr, operand);` |
| exprutil.c:21237 | take_address_of_or_reference_to_lvalue | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:21364 | take_reference_to_operand | alloc_unshared_constant | `set_temporary_address_constant(alloc_unshared_constant(con), addr_con);` |
| exprutil.c:21370 | take_reference_to_operand | alloc_node_for_constant | `expr = alloc_node_for_constant(alloc_unshared_constant(con));` |
| exprutil.c:21370 | take_reference_to_operand | alloc_unshared_constant | `expr = alloc_node_for_constant(alloc_unshared_constant(con));` |
| exprutil.c:21376 | take_reference_to_operand | make_constant_operand | `make_constant_operand(addr_con, operand);` |
| exprutil.c:21380 | take_reference_to_operand | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:21427 | conv_object_pointer_to_lvalue | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:22082 | conv_class_prvalue_operand_to_glvalue | make_node_from_operand | `node = make_node_from_operand(operand);` |
| exprutil.c:22704 | conv_glvalue_expr_to_prvalue | alloc_shareable_constant | `con_expr_value = alloc_shareable_constant(result_con);` |
| exprutil.c:22720 | conv_glvalue_expr_to_prvalue | alloc_shareable_constant | `con_expr_value = alloc_shareable_constant(result_con);` |
| exprutil.c:22793 | conv_glvalue_expr_to_prvalue | alloc_shareable_constant | `con_expr_value = alloc_shareable_constant(result_con);` |
| exprutil.c:22812 | conv_glvalue_expr_to_prvalue | alloc_shareable_constant | `con_expr_value = alloc_shareable_constant(result_con);` |
| exprutil.c:22895 | conv_glvalue_expr_to_prvalue | alloc_shareable_constant | `con_expr_value = alloc_shareable_constant(result_con);` |
| exprutil.c:22949 | conv_glvalue_expr_to_prvalue | alloc_shareable_constant | `con_expr_value = alloc_shareable_constant(result_con);` |
| exprutil.c:22991 | conv_glvalue_expr_to_prvalue | alloc_shareable_constant | `con_expr_value = alloc_shareable_constant(result_con);` |
| exprutil.c:23141 | conv_glvalue_expr_to_prvalue | alloc_unshared_constant | `con_expr_value = alloc_unshared_constant(con_expr_value);` |
| exprutil.c:23155 | conv_glvalue_expr_to_prvalue | alloc_shareable_constant | `con_expr_value = alloc_shareable_constant(con_copy);` |
| exprutil.c:23174 | conv_glvalue_expr_to_prvalue | alloc_shareable_constant | `con_expr_value = alloc_shareable_constant(result_con);` |
| exprutil.c:23218 | conv_glvalue_expr_to_prvalue | alloc_node_for_constant | `node = alloc_node_for_constant(con_expr_value);` |
| exprutil.c:23398 | conv_glvalue_to_prvalue | alloc_unshared_constant | `con_value = alloc_unshared_constant(con_value);` |
| exprutil.c:23405 | conv_glvalue_to_prvalue | make_node_from_operand | `node = make_node_from_operand(operand, TRUE);` |
| exprutil.c:23422 | conv_glvalue_to_prvalue | make_constant_operand | `make_constant_operand(con_value, operand);` |
| exprutil.c:23534 | make_lvalue_operand_from_compound_constant | copy_unshared_constant | `constant = copy_unshared_constant(constant);` |
| exprutil.c:23668 | do_array_to_pointer_conversion | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:23697 | do_array_to_pointer_conversion | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:23719 | do_array_to_pointer_conversion | make_constant_operand | `make_constant_operand(conaddr, operand);` |
| exprutil.c:23913 | conv_sym_for_member_operand_to_ptr_to_member | alloc_node_for_constant_operand | `an_expr_node_ptr node = alloc_node_for_constant_operand(operand);` |
| exprutil.c:23950 | conv_expr_function_designator_to_ptr_to_function | make_node_from_operand | `expr = make_node_from_operand(operand);` |
| exprutil.c:24023 | conv_expr_function_designator_to_ptr_to_function | make_constant_operand | `make_constant_operand(constant, operand);` |
| exprutil.c:24833 | call_named_member_function | make_constant_operand | `make_constant_operand(member_sym->variant.constant, &function_operand);` |
| exprutil.c:27486 | constraint_satisfied_full | move_local_constant_to_il | `allocated_cp = move_local_constant_to_il(&cp);` |
| exprutil.c:27489 | constraint_satisfied_full | alloc_node_for_constant | `expr = alloc_node_for_constant(allocated_cp);` |
| folding.c:194 | force_constant_to_be_dependent | alloc_shareable_constant | `a_constant_ptr wrapped_constant = alloc_shareable_constant(con);` |
| folding.c:216 | make_template_param_cast_constant | alloc_node_for_constant | `an_expr_node_ptr node = alloc_node_for_constant(old_constant), unwrapped_node;` |
| folding.c:248 | make_template_param_cast_constant | make_node_from_operand | `node = make_node_from_operand(&opnd);` |
| folding.c:2438 | type_change_constant_full | alloc_node_for_constant | `an_expr_node *node = alloc_node_for_constant(new_constant);` |
| folding.c:5568 | do_pdiff | alloc_shareable_constant | `result->variant.label_difference.from_address = alloc_shareable_constant(constant_2);` |
| folding.c:5570 | do_pdiff | alloc_shareable_constant | `result->variant.label_difference.to_address = alloc_shareable_constant(constant_1);` |
| folding.c:12535 | constant_value_at_address | copy_constant_for_constexpr_evaluation | `copy_constant_for_constexpr_evaluation(result_con, target_con);` |
| folding.c:12552 | constant_value_at_address | copy_unshared_constant | `result_con = copy_unshared_constant(zero_con);` |
| folding.c:12580 | constant_value_addressed_by_node | move_local_constant_to_il | `result_con = move_local_constant_to_il(&result_con);` |
| folding.c:12614 | fold_object_expr | alloc_shareable_constant | `a_constant_ptr con = alloc_shareable_constant(result_con);` |
| ifc_modules_read.c:8719 | load_enumerator_constant | alloc_unshared_constant | `result = alloc_unshared_constant(constant);` |
| ifc_modules_read.c:8751 | load_dimension_constant | alloc_unshared_constant | `result = alloc_unshared_constant(constant);` |
| il.c:6471 | explode_string_initializer | alloc_unshared_constant | `char_con = alloc_unshared_constant(char_val);` |
| il.c:6600 | find_expression_in_initializer | alloc_node_for_constant | `expr = alloc_node_for_constant(con);` |
| il.c:6739 | alloc_unshared_constant | alloc_unshared_constant_full | `return alloc_unshared_constant_full(cp, FALSE, FALSE);` |
| il.c:6760 | alloc_unshared_constant_in_region | alloc_unshared_constant | `result = alloc_unshared_constant(cp);` |
| il.c:7111 | i_copy_constant_full | alloc_shareable_constant | `new_constant = alloc_shareable_constant(new_constant);` |
| il.c:9953 | alloc_shareable_constant | alloc_unshared_constant | `scp = alloc_unshared_constant(cp);` |
| il.c:9956 | alloc_shareable_constant | alloc_unshared_constant | `scp = alloc_unshared_constant(cp);` |
| il.c:10154 | add_backing_expression_for_named_constant | alloc_node_for_constant | `cp->expr = alloc_node_for_constant(cp);` |
| il.c:10506 | make_zero_expr | alloc_node_for_constant | `result = alloc_node_for_constant(zero);` |
| il.c:10541 | make_one_expr | alloc_node_for_constant | `result = alloc_node_for_constant(one);` |
| il.c:17461 | fold_dynamic_var_init_if_possible | move_local_constant_to_il | `result = move_local_constant_to_il(&folded_value);` |
| il.c:17551 | initializer_constant | copy_unshared_constant | `con_val = copy_unshared_constant(con);` |
| il.c:19347 | alloc_node_for_constant | alloc_shareable_constant | `node_constant(node) = alloc_shareable_constant(constant);` |
| il.c:19381 | node_for_integer_constant | alloc_node_for_constant | `node = alloc_node_for_constant(constant);` |
| il.c:19398 | node_for_host_large_integer | alloc_node_for_constant | `node = alloc_node_for_constant(constant);` |
| il.c:19759 | alloc_copied_template_param_expr | alloc_node_for_constant | `expr = alloc_node_for_constant(constant);` |
| il.c:22421 | copy_template_param_unknown_entity_con | alloc_shareable_constant | `fcon = alloc_shareable_constant(tcon);` |
| il.c:22860 | substitute_reflection_constant | move_local_constant_to_il | `new_con = move_local_constant_to_il(&temp_con);` |
| il.c:22895 | substitute_reflection_constant | move_local_constant_to_il | `rvp->entity.ptr = (char*)move_local_constant_to_il(&temp_con);` |
| il.c:22957 | copy_template_param_con | copy_constant_for_rescan_if_needed | `copy_constant_for_rescan_if_needed(&con_copy, constant, options);` |
| il.c:23069 | copy_template_param_con | alloc_node_for_constant | `expr = alloc_node_for_constant(new_con);` |
| il.c:23287 | copy_template_param_con | alloc_unshared_constant | `bound_copy = alloc_unshared_constant(constant);` |
| il.c:23321 | copy_template_param_con | alloc_unshared_constant | `new_con = alloc_unshared_constant(constant);` |
| il.c:23324 | copy_template_param_con | alloc_unshared_constant | `new_con = alloc_unshared_constant(old_con);` |
| il.c:23376 | copy_template_param_con | alloc_unshared_constant | `other_con = alloc_unshared_constant(constant);` |
| il.c:23470 | copy_template_param_con | copy_constant_for_rescan_if_needed | `copy_constant_for_rescan_if_needed(&con_copy, constant, options);` |
| il.c:23628 | copy_template_param_con_with_substitution | alloc_shareable_constant | `con_copy = alloc_shareable_constant(constant);` |
| il.c:23689 | increment_template_dependent_enum_constant | alloc_unshared_constant | `a_constant_ptr prev_val = alloc_unshared_constant(con);` |
| il.c:23709 | increment_template_dependent_enum_constant | alloc_node_for_constant | `operands = alloc_node_for_constant(prev_val);` |
| il.c:23714 | increment_template_dependent_enum_constant | alloc_node_for_constant | `operands->next = alloc_node_for_constant(one_val);` |
| il.c:23893 | make_dummy_lvalue_expr | alloc_shareable_constant | `con = alloc_shareable_constant(zero_con);` |
| il.c:23906 | make_dummy_lvalue_expr | alloc_node_for_constant | `expr = alloc_node_for_constant(zero_con);` |
| il.c:24583 | i_copy_expr_tree | alloc_node_for_constant | `expr_copy = alloc_node_for_constant(constant);` |
| il.c:24601 | i_copy_expr_tree | alloc_node_for_constant | `expr_copy = alloc_node_for_constant(fs_constant(ck_reflection));` |
| inline.c:812 | adjust_copied_expression_for_inlining | alloc_shareable_constant [stock only] | `node_constant(expr) = alloc_shareable_constant(con);` |
| inline.c:986 | adjust_copied_expression_for_inlining | alloc_shareable_constant [stock only] | `node_constant(expr) = alloc_shareable_constant(constant);` |
| inline.c:1135 | copy_and_simplify_short_circuited_operation | alloc_shareable_constant [stock only] | `node_constant(expr) = alloc_shareable_constant(constant);` |
| inline.c:1574 | expand_statement_inline | alloc_node_for_constant [stock only] | `init_expr = alloc_node_for_constant( copy_constant_full(dip->variant.constant.ptr, (a_constant *)NULL, CE_DOING_INLINING_OF_FUNCTION_CALL));` |
| inline.c:1910 | do_inlining_of_call | alloc_node_for_constant [stock only] | `zero_node = alloc_node_for_constant(zero_constant);` |
| interpret.c:15474 | make_object_reflection_variable | move_local_constant_to_il | `result_cp = move_local_constant_to_il(&result_cp);` |
| interpret.c:15532 | do_constexpr_std_meta_reflect_constant | move_local_constant_to_il | `val_cp = move_local_constant_to_il(&val_cp);` |
| interpret.c:15586 | do_constexpr_std_meta_reflect_object | move_local_constant_to_il | `obj_cp = move_local_constant_to_il(&obj_cp);` |
| interpret.c:16345 | do_constexpr_std_meta_object_of | move_local_constant_to_il | `cp = move_local_constant_to_il(&cp);` |
| interpret.c:20976 | do_constexpr_std_meta_reflect_invoke | move_local_constant_to_il | `result_rvp->entity.ptr = (char*)move_local_constant_to_il(&result_con);` |
| interpret.c:36282 | copy_interpreter_object_to_constant | alloc_unshared_constant | `cp = alloc_unshared_constant(cp);` |
| interpret.c:37575 | interpret_dynamic_init_full | alloc_unshared_constant | `dip->variant.constant.ptr = alloc_unshared_constant(result_con);` |
| literals.c:2536 | add_string_literal_concat_part | alloc_unshared_constant | `a_constant_ptr new_con = alloc_unshared_constant(con);` |
| lower_c99.c:1909 | lower_c99_xincr_decr | alloc_node_for_constant [stock only] | `con_node = alloc_node_for_constant(con);` |
| lower_c99.c:2382 | lower_c99_complex_cast | alloc_node_for_constant [stock only] | `new_expr = make_comma_node(src, alloc_node_for_constant(zero_constant));` |
| lower_c99.c:2411 | lower_c99_complex_cast | alloc_node_for_constant [stock only] | `new_expr = make_comma_node(src, alloc_node_for_constant(zero_constant));` |
| lower_c99.c:2743 | lower_c99_fixed_point_cast | alloc_node_for_constant [stock only] | `new_expr = make_comma_node(src, alloc_node_for_constant(zero_constant));` |
| lower_c99.c:2752 | lower_c99_fixed_point_cast | alloc_node_for_constant [stock only] | `new_expr = make_comma_node(src, alloc_node_for_constant(zero_constant));` |
| lower_c99.c:3904 | lower_c99_constant_expr | alloc_unshared_constant_full [stock only] | `constant = alloc_unshared_constant_full(constant, TRUE, FALSE);` |
| lower_eh.c:1255 | make_typeinfo_name_constant | alloc_unshared_constant [stock only] | `string_con = alloc_unshared_constant(constant);` |
| lower_eh.c:1296 | make_typeinfo_name_constant | move_local_constant_to_il [stock only] | `addr_con = move_local_constant_to_il(&constant);` |
| lower_eh.c:2499 | lower_typeid | alloc_node_for_constant [stock only] | `null_constant_node = alloc_node_for_constant(null_constant);` |
| lower_eh.c:4155 | clone_raw_region_table_entry | alloc_unshared_constant_full [stock only] | `copy_con = alloc_unshared_constant_full(source_con, TRUE, FALSE);` |
| lower_eh.c:4970 | add_eh_function_prologue | alloc_node_for_constant [stock only] | `spec_array_node = alloc_node_for_constant(null_constant);` |
| lower_eh.c:5441 | initialize_eh_stack_entry_for_try | alloc_node_for_constant [stock only] | `(void)insert_assignment_statement(try_frame_catch_entries, (an_expr_operator_kind)eok_assign, alloc_node_for_constant(null_constant), insert_location);` |
| lower_eh.c:5455 | initialize_eh_stack_entry_for_try | alloc_node_for_constant [stock only] | `(void)insert_assignment_statement(try_frame_rtinfo, (an_expr_operator_kind)eok_assign, alloc_node_for_constant(null_constant), insert_location);` |
| lower_eh.c:5772 | lower_try_block | alloc_node_for_constant [stock only] | `null_node = alloc_node_for_constant(null_con);` |
| lower_il.c:2136 | node_for_promoted_integer_constant | alloc_node_for_constant [stock only] | `node = alloc_node_for_constant(constant);` |
| lower_il.c:2474 | make_operands_for_ne_0 | alloc_node_for_constant [stock only] | `expr->next = alloc_node_for_constant(zero);` |
| lower_il.c:4315 | assoc_var_for_constant | copy_unshared_constant [stock only] | `(void)make_local_static_variable_init(assoc_var, innermost_function_scope, (an_init_kind)initk_static, copy_unshared_constant(constant), (a_dynamic_init_ptr)NULL);` |
| lower_il.c:4479 | lower_zero_initialization | move_local_constant_to_il [stock only] | `con = move_local_constant_to_il(&zero_con);` |
| lower_il.c:4500 | lower_zero_initialization | move_local_constant_to_il [stock only] | `con = move_local_constant_to_il(&zero_con);` |
| lower_il.c:10875 | add_null_preservation_code | alloc_node_for_constant [stock only] | `null_constant_node = alloc_node_for_constant(null_constant);` |
| lower_il.c:11413 | lower_pm_related_class_cast | alloc_node_for_constant [stock only] | `offset_node = alloc_node_for_constant(offset_constant);` |
| lower_il.c:11475 | lower_pm_related_class_cast | alloc_node_for_constant [stock only] | `offset_node = alloc_node_for_constant(offset_constant);` |
| lower_il.c:11537 | lower_dynamic_cast | alloc_node_for_constant [stock only] | `null_constant_node = alloc_node_for_constant(constant);` |
| lower_il.c:11644 | lower_dynamic_cast | alloc_node_for_constant [stock only] | `desired_type_node = alloc_node_for_constant(constant);` |
| lower_il.c:11658 | lower_dynamic_cast | alloc_node_for_constant [stock only] | `static_type_node = alloc_node_for_constant(constant);` |
| lower_il.c:11741 | lower_dynamic_cast | alloc_node_for_constant [stock only] | `bad_cast_node = make_comma_node(bad_cast_node, alloc_node_for_constant(constant));` |
| lower_il.c:11759 | lower_dynamic_cast | alloc_node_for_constant [stock only] | `null_constant_node = alloc_node_for_constant(constant);` |
| lower_il.c:11915 | lower_bool_incr_decr | alloc_node_for_constant [stock only] | `result_value_node = alloc_node_for_constant(result_constant);` |
| lower_il.c:11946 | lower_bool_incr_decr | alloc_node_for_constant [stock only] | `result_value_node = alloc_node_for_constant(result_constant);` |
| lower_il.c:13652 | expr_for_pmf_component | alloc_node_for_constant [stock only] | `comp_expr = alloc_node_for_constant(constant);` |
| lower_il.c:14601 | wrap_throw | alloc_node_for_constant [stock only] | `zero_node = alloc_node_for_constant(null_constant);` |
| lower_il.c:14649 | rewrite_discarded_lvalue_as_rvalue | alloc_node_for_constant [stock only] | `zero_node = alloc_node_for_constant(zero_con);` |
| lower_il.c:16386 | spaceship_result_constant_expr | alloc_node_for_constant [stock only] | `result_expr = alloc_node_for_constant(aggr);` |
| lower_il.c:16758 | lower_expr_full | copy_unshared_constant [stock only] | `new_con = copy_unshared_constant(old_con);` |
| lower_il.c:17751 | normalize_boolean_controlling_expr_if_needed | alloc_shareable_constant [stock only] | `node_constant(expr) = alloc_shareable_constant(norm_con);` |
| lower_init.c:432 | make_vtbl_address_node | alloc_node_for_constant [stock only] | `var_node = alloc_node_for_constant(addr_constant);` |
| lower_init.c:469 | do_ptr_to_data_member_arg_promotion_on_node | alloc_shareable_constant [stock only] | `node_constant(expr) = alloc_shareable_constant(con);` |
| lower_init.c:806 | make_expr_for_zero_of_proper_type | alloc_node_for_constant [stock only] | `expr = alloc_node_for_constant(zero_con);` |
| lower_init.c:1624 | alloc_node_for_lowered_zero_of_proper_type | alloc_node_for_constant [stock only] | `expr = alloc_node_for_constant(zero_constant);` |
| lower_init.c:1712 | add_init_assignment | alloc_node_for_constant [stock only] | `init_val_node = alloc_node_for_constant(con);` |
| lower_init.c:2250 | make_ctor_implied_arg_list | alloc_node_for_constant [stock only] | `implied_arg_node = alloc_node_for_constant(null_constant);` |
| lower_init.c:2336 | make_dtor_implied_arg_list | alloc_node_for_constant [stock only] | `implied_arg_node = alloc_node_for_constant(null_constant);` |
| lower_init.c:2724 | num_elem_node_from_count | alloc_node_for_constant [stock only] | `num_elem_node = alloc_node_for_constant(num_elem_constant);` |
| lower_init.c:2839 | num_elem_node_if_array | alloc_node_for_constant [stock only] | `num_elem_node->next = alloc_node_for_constant(starting_elem_constant);` |
| lower_init.c:2904 | expr_for_pointer_to_routine | alloc_node_for_constant [stock only] | `expr = alloc_node_for_constant(null_constant);` |
| lower_init.c:5151 | define_default_version_of_routine | alloc_node_for_constant [stock only] | `this_arg = alloc_node_for_constant(null_this);` |
| lower_init.c:7544 | init_conditional_flag_var | alloc_node_for_constant [stock only] | `(void)insert_assignment_statement(var_lvalue_expr(cond_var), (an_expr_operator_kind)eok_assign, alloc_node_for_constant(zero_constant), insert_location);` |
| lower_init.c:7557 | init_conditional_flag_var | move_local_constant_to_il [stock only] | `init_dip->variant.constant.ptr = move_local_constant_to_il(&zero_constant);` |
| lower_init.c:8021 | record_needed_destruction | alloc_node_for_constant [stock only] | `object_node = alloc_node_for_constant(object_con);` |
| lower_init.c:8023 | record_needed_destruction | alloc_node_for_constant [stock only] | `dtor_node = add_cast(alloc_node_for_constant(dtor_con), make_cxa_dtor_type());` |
| lower_init.c:10636 | lower_dynamic_init | move_local_constant_to_il [stock only] | `simple_constant = move_local_constant_to_il(&con);` |
| lower_init.c:10998 | lower_dynamic_init | alloc_node_for_constant [stock only] | `overwrite_node(master_entry_assignment, alloc_node_for_constant(zero_con));` |
| lower_init.c:11230 | lower_dynamic_init | copy_unshared_constant [stock only] | `simple_constant = copy_unshared_constant(simple_constant);` |
| lower_init.c:11550 | insert_runtime_array_length_check | alloc_node_for_constant [stock only] | `max_elem_node = alloc_node_for_constant(max_elements_constant);` |
| lower_init.c:11554 | insert_runtime_array_length_check | alloc_node_for_constant [stock only] | `max_elem_node = alloc_node_for_constant(max_elements_constant);` |
| lower_init.c:11559 | insert_runtime_array_length_check | alloc_node_for_constant [stock only] | `max_elem_node->next = alloc_node_for_constant(elem_size_constant);` |
| lower_init.c:11621 | insert_runtime_array_length_check | alloc_node_for_constant [stock only] | `temp_node->next = alloc_node_for_constant(zero_constant);` |
| lower_init.c:11797 | size_arg_for_new | alloc_node_for_constant [stock only] | `number_of_bytes = alloc_node_for_constant(constant);` |
| lower_init.c:11812 | size_arg_for_new | alloc_node_for_constant [stock only] | `number_of_elements = alloc_node_for_constant(constant);` |
| lower_init.c:12382 | lower_array_new | alloc_node_for_constant [stock only] | `vec_new_node->next = alloc_node_for_constant(null_constant);` |
| lower_init.c:12995 | lower_new | alloc_node_for_constant [stock only] | `null_node = alloc_node_for_constant(null_constant);` |
| lower_init.c:14242 | make_init_zero_constant | move_local_constant_to_il [stock only] | `con = move_local_constant_to_il(&zero_constant);` |
| lower_init.c:14408 | split_constant_if_repeated | copy_unshared_constant [stock only] | `simple_con = copy_unshared_constant(rep_con);` |
| lower_init.c:14439 | split_constant_if_repeated | copy_unshared_constant [stock only] | `a_constant_ptr pruned_con = copy_unshared_constant(rep_con);` |
| lower_init.c:14481 | split_constant_if_repeated | copy_unshared_constant [stock only] | `rep_con_copy = copy_unshared_constant(rep_con);` |
| lower_init.c:14861 | combine_initializers_with_implicit_initialization | copy_unshared_constant [stock only] | `dip->variant.constant.ptr = copy_unshared_constant(cp);` |
| lower_init.c:15769 | define_construction_vtbls_array | move_local_constant_to_il [stock only] | `conp = move_local_constant_to_il(&con);` |
| lower_init.c:16780 | initialize_vptr | alloc_unshared_constant [stock only] | `vptr_con = alloc_unshared_constant(vptr_con);` |
| lower_init.c:17093 | add_usual_constructor_wrapper_code | alloc_node_for_constant [stock only] | `null_constant_node = alloc_node_for_constant(null_constant);` |
| lower_init.c:18392 | lower_destructor_code | alloc_node_for_constant [stock only] | `null_constant_node = alloc_node_for_constant(null_constant);` |
| lower_init.c:19937 | conv_uuid_constant | move_local_constant_to_il [stock only] | `con_ptr = move_local_constant_to_il(&con);` |
| lower_init.c:20299 | make_expr_for_string_literal | alloc_node_for_constant [stock only] | `result = alloc_node_for_constant(addr_con);` |
| lower_init.c:20413 | assign_function_constant | alloc_node_for_constant [stock only] | `comp_expr = alloc_node_for_constant(function_constant);` |
| ms_attrib.c:1766 | get_string_constant_for_token | alloc_shareable_constant | `if (result != NULL) result = alloc_shareable_constant(result);` |
| overload.c:3256 | determine_arg_match_level | make_constant_operand | `make_constant_operand(con_var_value, &implicit_arg_operand);` |
| overload.c:5792 | eval_enable_if_attributes | make_constant_operand | `make_constant_operand(args[k], &converted_opnd);` |
| overload.c:6083 | determine_function_viability | make_node_from_operand | `an_expr_node *new_this_expr = make_node_from_operand(bound_function_selector);` |
| overload.c:12745 | combine_unneeded_selector_with_operand | make_node_from_operand | `selector_expr = make_node_from_operand(bound_function_selector);` |
| overload.c:12746 | combine_unneeded_selector_with_operand | make_node_from_operand | `orig_expr = make_node_from_operand(operand);` |
| overload.c:12784 | combine_unneeded_selector_with_operand | make_constant_operand | `make_constant_operand(node_constant(stripped_orig_expr), operand);` |
| overload.c:13573 | this_expr_node_for_lambda_closure | make_node_from_operand | `return make_node_from_operand(&opnd);` |
| overload.c:14885 | expr_for_param_array_element_arg | make_node_from_operand_for_expr_list | `expr = make_node_from_operand_for_expr_list(operand);` |
| overload.c:15143 | process_call_argument | make_node_from_operand_for_expr_list | `expr = make_node_from_operand_for_expr_list(operand);` |
| overload.c:15201 | process_call_argument | make_node_from_operand | `obtain_format_string_from_arg(make_node_from_operand(operand), arg_block);` |
| overload.c:15496 | convert_arg_list_to_expr_list | make_node_from_operand_for_expr_list | `local_expr_tail = *expr_node = make_node_from_operand_for_expr_list( operand_of_arg_list_elem(alep));` |
| overload.c:15650 | node_for_arg_of_overloaded_function_call | make_node_from_operand_for_expr_list | `arg = make_node_from_operand_for_expr_list(&operand);` |
| overload.c:15682 | node_for_arg_of_overloaded_function_call | make_node_from_operand_for_expr_list | `arg = make_node_from_operand_for_expr_list( operand_of_arg_list_elem(alep));` |
| overload.c:20569 | f_check_for_operator_overloading | clone_operand | `clone_operand(operand_1, &operand_1_clone, TRUE, &temp_init_used, FALSE);` |
| overload.c:20582 | f_check_for_operator_overloading | clone_operand | `clone_operand(operand_1, &operand_1_clone_2, TRUE, &local_temp_init_used, FALSE);` |
| overload.c:20586 | f_check_for_operator_overloading | make_node_from_operand | `temp_init_expr = make_node_from_operand(operand_1);` |
| overload.c:20933 | f_check_for_operator_overloading | make_node_from_operand | `rhs_node = make_node_from_operand(source_op);` |
| overload.c:20935 | f_check_for_operator_overloading | make_node_from_operand | `lhs_node = make_node_from_operand(bound_function_selector);` |
| overload.c:22910 | prep_class_bitwise_copy_operand | make_constant_operand | `make_constant_operand(result_con, source_operand);` |
| overload.c:22981 | set_up_for_conversion_function_call | make_node_from_operand | `*arg_expr_list = make_node_from_operand(operand);` |
| overload.c:23047 | set_up_for_constructor_call | make_node_from_operand | `*arg_expr_list = make_node_from_operand(operand);` |
| overload.c:23069 | set_up_for_constructor_call | make_node_from_operand | `*arg_expr_list = make_node_from_operand(operand);` |
| overload.c:23197 | temp_init_by_bitwise_copy_from_operand | make_node_from_operand | `dip->variant.expression = make_node_from_operand(operand);` |
| overload.c:23199 | temp_init_by_bitwise_copy_from_operand | make_node_from_operand | `dip->variant.bitwise_copy.source = make_node_from_operand(operand);` |
| overload.c:23202 | temp_init_by_bitwise_copy_from_operand | extract_constant_from_operand | `extract_constant_from_operand(operand, con);` |
| overload.c:23203 | temp_init_by_bitwise_copy_from_operand | move_local_constant_to_il | `set_dynamic_init_constant(dip, move_local_constant_to_il(&con));` |
| overload.c:24361 | determine_dynamic_init_for_class_init | alloc_unshared_constant | `set_dynamic_init_constant( dip, alloc_unshared_constant(&source_operand->variant.constant));` |
| overload.c:24363 | determine_dynamic_init_for_class_init | make_node_from_operand | `dip->variant.expression = make_node_from_operand(source_operand);` |
| overload.c:24372 | determine_dynamic_init_for_class_init | make_node_from_operand | `dip = alloc_expr_ctor_dynamic_init((a_routine_ptr)NULL, make_node_from_operand(source_operand), dest_type, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, &source_operand->position);` |
| overload.c:24397 | determine_dynamic_init_for_class_init | alloc_unshared_constant | `set_dynamic_init_constant( dip, alloc_unshared_constant(node_constant(arg_expr_list)));` |
| overload.c:24978 | skip_to_top_temporary | make_node_from_operand | `new_node = make_node_from_operand(&local_operand);` |
| overload.c:26779 | value_initialization | move_local_constant_to_il | `*p_constant = move_local_constant_to_il(&con);` |
| overload.c:27133 | make_initializer_list_object | move_local_constant_to_il | `con = move_local_constant_to_il(&constant);` |
| overload.c:27309 | make_initializer_list_object | make_constant_operand | `make_constant_operand(folded_con, operand);` |
| overload.c:27433 | unshared_constant_from_operand | extract_constant_from_operand | `extract_constant_from_operand(operand, con);` |
| overload.c:27434 | unshared_constant_from_operand | move_local_constant_to_il | `result = move_local_constant_to_il(&con);` |
| overload.c:28072 | prep_list_initializer | move_local_constant_to_il | `constant = move_local_constant_to_il(&con);` |
| overload.c:28550 | prep_list_initializer | unshared_constant_from_operand | `constant = unshared_constant_from_operand(&operand);` |
| overload.c:28647 | prep_list_initializer | make_constant_operand | `make_constant_operand(constant, result);` |
| overload.c:28699 | prep_list_initializer | unshared_constant_from_operand | `is->init_con = unshared_constant_from_operand(&operand);` |
| overload.c:28727 | prep_list_initializer | unshared_constant_from_operand | `set_dynamic_init_constant( dip, unshared_constant_from_operand(&operand));` |
| overload.c:28730 | prep_list_initializer | make_node_from_operand | `dip->variant.expression = make_node_from_operand(&operand);` |
| overload.c:29328 | prep_transparent_union_conversion_operand | extract_constant_from_operand | `extract_constant_from_operand(source_operand, member_con);` |
| overload.c:29345 | prep_transparent_union_conversion_operand | make_constant_operand | `make_constant_operand(aggr_con, source_operand);` |
| preproc.c:3527 | ident_directive | alloc_unshared_constant | `cp = alloc_unshared_constant(&const_for_curr_token);` |
| preproc.c:4819 | microsoft_comment_pragma | alloc_unshared_constant | `cp = alloc_unshared_constant(&const_for_curr_token);` |
| statements.c:6207 | install_folded_expansion_initializer | move_local_constant_to_il | `set_dynamic_init_constant(dip, move_local_constant_to_il(p_con));` |
| statements.c:8294 | check_void_return_okay | alloc_node_for_constant | `*return_expr = alloc_node_for_constant(zero);` |
| sys_predef.c:2695 | enter_unscoped_enumerators | alloc_unshared_constant | `enum_con = alloc_unshared_constant(constant);` |
| templates.c:9987 | instantiate_make_integer_seq | alloc_unshared_constant_in_region | `tap->variant.constant = alloc_unshared_constant_in_region(con, TRUE);` |
| templates.c:14725 | matches_noexcept_operand | move_local_constant_to_il | `(void)move_local_constant_to_il(&cp);` |
| templates.c:16441 | conv_nontype_arg_to_required_type | copy_unshared_constant | `tap->variant.constant = copy_unshared_constant(constant);` |
| templates.c:17500 | copy_array_type_with_substitution | move_local_constant_to_il | `new_cp = move_local_constant_to_il(&constant);` |
| templates.c:18555 | copy_pack_index_type_with_substitution | move_local_constant_to_il | `index_constant = move_local_constant_to_il(&local_index_constant);` |
| templates.c:18633 | copy_pack_index_type_with_substitution | make_constant_operand | `make_constant_operand(index_constant, &index_operand);` |
| templates.c:18634 | copy_pack_index_type_with_substitution | make_node_from_operand | `new_index_expr = make_node_from_operand(&index_operand);` |

## D. Byte copies (memcpy and friends)

AST search for every `memcpy`/`memmove`/`bcopy` with an argument of type pointer to one of the four types (casts stripped):
one line only.

| site | function | what |
|---|---|---|
| exprutil.h:577 | an_operand::copy_from | copies an operand without its union (`offsetof(an_operand, variant)`); the constant is copied by the assignment at exprutil.h:584 |

Byte copies that no type-based search names, read by hand (not copies that make a new constant in a front-end pass):
`trans_copy.c:434,467` (translation unit copy, whole IL entries by size table: keeps every bit), `il_write.c:683,722` (IL
write: keeps every bit), `exprutil.c:4752` (copies an `an_expr_rescan_info_entry` without its `saved_operand`).  `lower_il.c:15308`
reads a constant's bytes for a checksum.

## E. What the method cannot see

- **Code that neither build compiles** (`#if` FALSE): 8 call lines of the hand-on functions found by a text search and by neither
  method, all in `#if !IA64_ABI` branches: `lower_eh.c:1286, 2511, 6052, 6176`, `lower_init.c:2227, 2749, 3449, 12808`.  A raw
  copy (`*a = *b`) in compiled-out code would not show at all and no text search can name it.  Configurations not built: the other
  presets (macOS-like, Windows-like, legacy, variants, 32-bit).
- **A copy that goes field by field** (`x->variant = y->variant`, `set_integer_constant` from another constant's value): it
  is not a copy of the constant and does not carry a field of it along; not listed.
- **Byte copies of generic IL entries** (part D): a `void*`/`char*` copy by size carries no type.
- **A union that holds a constant, copied whole**: the only one is `an_operand`, whose own `operator=` is listed; a new one would be
  silent (tested: clang reports nothing for the bytewise union copy).
- **A new function that hands a constant on** (besides the 23 names of parts B and C) shows as the raw copy inside it, but its callers
  are not listed.  129 functions copy a constant or an operand out of a parameter of their own (mostly operand to operand:
  `cast_operand_full`, `clone_operand`, the `prep_*_operand` family); their own copies are in part A or B, their callers are
  listed only for the 23 names.
