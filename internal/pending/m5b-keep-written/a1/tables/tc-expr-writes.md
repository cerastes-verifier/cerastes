# T-C: writes to a_constant's expression field and scope-reference flag, pin 9a224d16f2

Method: clang-query over both builds (`S/tools/tc_writes.sh`): every assignment to, and every `&` of, the fields `expr` and
`local_expr_ref` of `a_constant`, and of the same names in the structs nested in it (its template-parameter variant).  Blind:
code neither build compiles; whole-constant copies (those are `tc-compiler-list.md` part A/B, and they carry both fields; `copy_constant`
then sets `local_expr_ref` FALSE, il.c:6304); `clear_constant` and `alloc_*` writes are listed like any other; a write
through a pointer obtained by `&con->expr` shows only where the address is taken.
`[.. only]`: seen in one build only.  The memberwise assignments of a_constant's own implicit `operator=` (the whole-constant
copies) are left out.

## a_constant::expr (assignment): 121 lines

| site | function | assigned | statement |
|---|---|---|---|
| attribute.c:7459 | copy_of_attributes_with_substitution | `NULL` | `aap->variant.constant->expr = NULL;` |
| attribute.c:7465 | copy_of_attributes_with_substitution | `saved_expr` | `aap->variant.constant->expr = saved_expr;` |
| class_decl.c:22075 | scan_nonstatic_data_member | `NULL` | `decl_info->bit_field_size->expr = NULL;` |
| decl_spec.c:6037 | scan_enumerator_list | `NULL` | `constant->expr = NULL;` |
| declarator.c:5243 | array_declarator | `constant->expr` | `il_constant->expr = constant->expr;` |
| expr.c:5453 | fold_gnu_call_if_possible | `call` | `op->variant.constant.expr = call;` |
| expr.c:5581 | scan_expr_for_builtin_choose_expr | `node` | `result->variant.constant.expr = node;` |
| expr.c:5914 | scan_builtin_pseudo_call | `backing_expr` | `result_op->variant.constant.expr = backing_expr;` |
| expr.c:9348 | make_field_selection_operand | `orig_operand.variant.expression` | `result->variant.constant.expr = orig_operand.variant.expression;` |
| expr.c:15474 | scan_sizeof_operator | `make_sizeof_expr(kind, is_type, orig_sizeof_type, &operand, (an_operand *)NULL)` | `constant->expr = make_sizeof_expr(kind, is_type, orig_sizeof_type, &operand, (an_operand *)NULL);` |
| expr.c:15772 | scan_alignof_operator | `make_sizeof_expr(enk_alignof, is_type, alignof_type, &operand, (an_operand *)NUL` | `constant->expr = make_sizeof_expr(enk_alignof, is_type, alignof_type, &operand, (an_operand *)NULL);` |
| expr.c:18097 | scan_builtin_complex | `expr` | `result_con->expr = expr;` |
| expr.c:20344 | scan_c11_generic_selection | `result_expr` | `result->variant.constant.expr = result_expr;` |
| expr.c:20477 | scan_noexcept_operator | `make_operator_node( (an_expr_operator_kind)eok_noexcept, bool_type(), operand_ex` | `result_constant->expr = make_operator_node( (an_expr_operator_kind)eok_noexcept, bool_type(), operand_expr);` |
| expr.c:20700 | make_typeid_operand | `make_typeid_node(typeid_type, typeid_expr, FALSE, is_cli_typeid, result_type)` | `typeid_con->expr = make_typeid_node(typeid_type, typeid_expr, FALSE, is_cli_typeid, result_type);` |
| expr.c:30228 | scan_gnu_statement_expression | `expr` | `con->expr = expr;` |
| expr.c:30724 | scan_cast_or_expr | `expr` | `result->variant.constant.expr = expr;` |
| expr.c:31683 | scan_functional_notation_type_conversion | `temp_init_node` | `result->variant.constant.expr = temp_init_node;` |
| expr.c:34758 | make_defaulted_final_spaceship_return | `NULL` | `result.variant.constant.expr = NULL;` |
| expr.c:35761 | scan_logical_operator | `make_node_from_operand(&temp_operand)` | `result->variant.constant.expr = make_node_from_operand(&temp_operand);` |
| expr.c:41972 | scan_identifier | `node` | `con->expr = node;` |
| expr.c:43342 | mark_operand_as_gnu_extension | `expr` | `op->variant.constant.expr = expr;` |
| expr.c:44150 | scan_requires_expr | `node` | `result->variant.constant.expr = node;` |
| expr.c:44995 | matches_std_string_literal_operator_template | `make_node_from_operand(&arg_op)` | `tap->variant.constant->expr = make_node_from_operand(&arg_op);` |
| expr.c:45272 | make_implicit_operands_for_literal_operator_call | `NULL` | `node_constant(arg_list)->expr = NULL;` |
| expr.c:45275 | make_implicit_operands_for_literal_operator_call | `NULL` | `node_constant(arg_list->next)->expr = NULL;` |
| expr.c:47653 | scan_bool_constant_expression | `NULL` | `constant->expr = NULL;` |
| expr.c:53035 | call_via_reflections | `NULL` | `call.variant.constant.expr = NULL;` |
| expr.c:53287 | prep_default_arg_expr | `NULL` | `con->expr = NULL;` |
| expr.c:53292 | prep_default_arg_expr | `saved_backing_expr` | `con->expr = saved_backing_expr;` |
| expr.c:54914 | prep_nontype_template_argument_initializer | `NULL` | `constant->expr = NULL;` |
| expr.c:55260 | scan_template_argument_constant_expression | `NULL` | `constant->expr = NULL;` |
| expr.c:56809 | rescan_expr_with_substitution_internal | `NULL` | `if (is_constant_operand(result)) result->variant.constant.expr = NULL;` |
| expr.c:58286 | scan_case_label_constant | `alloc_node_for_constant(orig_constant)` | `case_con->expr = alloc_node_for_constant(orig_constant);` |
| exprutil.c:4217 | clone_operand | `NULL` | `operand->variant.constant.expr = NULL;` |
| exprutil.c:6581 | force_operand_to_constant_if_possible_full | `operand->variant.expression` | `conaddr->expr = operand->variant.expression;` |
| exprutil.c:6620 | expr_interpret_expression_operand | `NULL` | `constant->expr = NULL;` |
| exprutil.c:6741 | reclaim_fs_nodes_of_operand | `NULL` | `opnd->variant.constant.expr = NULL;` |
| exprutil.c:6925 | extract_constant_from_operand | `expr` | `constant->expr = expr;` |
| exprutil.c:6946 | extract_constant_from_operand | `NULL` | `constant->expr = NULL;` |
| exprutil.c:8726 | make_sym_constant_operand | `NULL` | `constant.expr = NULL;` |
| exprutil.c:10210 | prep_generic_template_argument_list | `NULL` | `constant->expr = NULL;` |
| exprutil.c:10215 | prep_generic_template_argument_list | `NULL` | `constant->expr = NULL;` |
| exprutil.c:10732 | cast_operand_full | `orig_expr` | `local_con->expr = orig_expr;` |
| exprutil.c:10768 | cast_operand_full | `make_node_from_operand(operand)` | `local_con->expr = make_node_from_operand(operand);` |
| exprutil.c:16005 | do_binary_operation_full | `result_expr.variant.expression` | `result->variant.constant.expr = result_expr.variant.expression;` |
| exprutil.c:16946 | do_unary_operation | `result_expr.variant.expression` | `result_constant->expr = result_expr.variant.expression;` |
| exprutil.c:17370 | do_question_operation | `result_expr.variant.expression` | `result->variant.constant.expr = result_expr.variant.expression;` |
| exprutil.c:18050 | var_constant_value_full | `NULL` | `con_val->expr = NULL;` |
| exprutil.c:18072 | var_constant_value_full | `backing_expr` | `con_val->expr = backing_expr;` |
| exprutil.c:21295 | take_address_of_or_reference_to_lvalue | `expr` | `operand->variant.constant.expr = expr;` |
| exprutil.c:23142 | conv_glvalue_expr_to_prvalue | `node` | `con_expr_value->expr = node;` |
| exprutil.c:23154 | conv_glvalue_expr_to_prvalue | `NULL` | `con_copy->expr = NULL;` |
| exprutil.c:23399 | conv_glvalue_to_prvalue | `var_rvalue_expr(var)` | `con_value->expr = var_rvalue_expr(var);` |
| exprutil.c:23747 | do_array_to_pointer_conversion | `expr` | `operand->variant.constant.expr = expr;` |
| exprutil.c:24064 | conv_expr_function_designator_to_ptr_to_function | `expr` | `operand->variant.constant.expr = expr;` |
| folding.c:266 | implicit_or_explicit_cast | `make_operator_node((an_expr_operator_kind)eok_cast, new_type, cp->expr)` | `cp->expr = make_operator_node((an_expr_operator_kind)eok_cast, new_type, cp->expr);` |
| folding.c:1240 | fold_base_class_cast | `NULL` | `constant_1->expr = NULL;` |
| folding.c:1394 | fold_base_class_cast | `expr` | `result->expr = expr;` |
| folding.c:1446 | fold_derived_class_cast | `NULL` | `constant_1->expr = NULL;` |
| folding.c:1530 | fold_derived_class_cast | `expr` | `result->expr = expr;` |
| folding.c:2821 | type_change_constant_full | `constant->expr` | `new_constant->expr = constant->expr;` |
| folding.c:2829 | type_change_constant_full | `cast_expr` | `new_constant->expr = cast_expr;` |
| folding.c:2832 | type_change_constant_full | `NULL` | `new_constant->expr = NULL;` |
| folding.c:7317 | constant_glvalue_address_full | `NULL` | `con->expr = NULL;` |
| folding.c:8129 | fold_offsetof | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:8212 | fold_is_base_of | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:8308 | fold_is_convertible_to | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:8350 | fold_reference_binds_to_temporary | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:8409 | fold_is_invocable | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:8488 | fold_is_constructible | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:8535 | fold_is_destructible | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:8586 | fold_is_assignable | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10153 | fold_unary_type_trait_helper | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10205 | fold_types_compatible | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10247 | fold_is_same | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10374 | fold_builtin_has_attribute | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10411 | fold_is_layout_compatible | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10470 | fold_is_pointer_interconvertible_base_of | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10588 | fold_is_pointer_interconvertible_with_class | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10715 | fold_is_corresponding_member | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10787 | fold_array_intrinsic | `expr` | `if (maintain_expression) constant->expr = expr;` |
| folding.c:10852 | fold_synthesizes_from_spaceship | `expr` | `if (maintain_expr) constant->expr = expr;` |
| folding.c:12678 | add_temp_init_backing_expression | `expr` | `con->expr = expr;` |
| il.c:5686 | fix_memory_region_problems_in_copied_constant | `NULL` | `cp->expr = NULL;` |
| il.c:5702 | fix_memory_region_problems_in_copied_constant | `NULL` | `cp->expr = NULL;` |
| il.c:7090 | i_copy_constant_full | `NULL` | `new_constant->expr = NULL;` |
| il.c:7096 | i_copy_constant_full | `NULL` | `new_constant->expr = NULL;` |
| il.c:7108 | i_copy_constant_full | `i_copy_expr_tree(new_constant->expr, options, cblock)` | `new_constant->expr = i_copy_expr_tree(new_constant->expr, options, cblock);` |
| il.c:9947 [stock only] | alloc_shareable_constant | `NULL` | `cp->expr = NULL;` |
| il.c:10154 | add_backing_expression_for_named_constant | `alloc_node_for_constant(cp)` | `cp->expr = alloc_node_for_constant(cp);` |
| il.c:10711 | make_cli_array_constant | `gcnew_expr` | `array_con->expr = gcnew_expr;` |
| il.c:21830 | copy_template_param_expr | `NULL` | `constant->expr = NULL;` |
| il.c:22813 | copy_constant_for_rescan_if_needed | `NULL` | `caller_con->expr = NULL;` |
| il.c:22964 | copy_template_param_con | `copy_expr_tree(constant->expr, CE_NO_OPTIONS)` | `constant->expr = copy_expr_tree(constant->expr, CE_NO_OPTIONS);` |
| il.c:23455 | copy_template_param_con | `NULL` | `constant->expr = NULL;` |
| il.c:23465 | copy_template_param_con | `NULL` | `constant->expr = NULL;` |
| il_alloc.c:932 | clear_constant | `NULL` | `cp->expr = NULL;` |
| il_to_str.c:587 | form_a_template_arg | `NULL` | `con->expr = NULL;` |
| il_to_str.c:607 [stock only] | form_a_template_arg | `NULL` | `con->expr = NULL;` |
| il_to_str.c:636 | form_a_template_arg | `NULL` | `con->expr = NULL;` |
| il_to_str.c:699 | form_a_template_arg | `saved_expr` | `con->expr = saved_expr;` |
| inline.c:814 [stock only] | adjust_copied_expression_for_inlining | `NULL` | `node_constant(expr)->expr = NULL;` |
| inline.c:984 [stock only] | adjust_copied_expression_for_inlining | `NULL` | `constant->expr = NULL;` |
| interpret.c:9991 | convert_exception_pointer | `NULL` | `addr_con->expr = NULL;` |
| interpret.c:23981 | do_constexpr_eval_token_sequence | `NULL` | `cp->expr = NULL;` |
| interpret.c:30597 | process_expr_work | `NULL` | `addr_con->expr = NULL;` |
| interpret.c:34786 | process_expr_work | `NULL` | `addr_con->expr = NULL;` |
| interpret.c:34796 | process_expr_work | `backing_expr` | `addr_con->expr = backing_expr;` |
| interpret.c:34897 | process_expr_work | `NULL` | `addr_con->expr = NULL;` |
| interpret.c:34907 | process_expr_work | `backing_expr` | `addr_con->expr = backing_expr;` |
| interpret.c:36868 | evaluate_expr | `expr` | `result_con->expr = expr;` |
| interpret.c:36948 | interpret_bool_assertion | `expr` | `result_con->expr = expr;` |
| interpret.c:37301 | interpret_constexpr_call | `call_expr` | `result_con->expr = call_expr;` |
| interpret.c:37599 | interpret_dynamic_init_full | `dip->variant.expression` | `result_con->expr = dip->variant.expression;` |
| interpret.c:37601 | interpret_dynamic_init_full | `alloc_expr_node((an_expr_node_kind)enk_initializer)` | `result_con->expr = alloc_expr_node((an_expr_node_kind)enk_initializer);` |
| lower_il.c:16759 [stock only] | lower_expr_full | `NULL` | `new_con->expr = NULL;` |
| lower_il.c:17748 [stock only] | normalize_boolean_controlling_expr_if_needed | `backing_expr` | `norm_con->expr = backing_expr;` |
| overload.c:12825 | combine_unneeded_selector_with_operand | `expr` | `operand->variant.constant.expr = expr;` |
| overload.c:22908 | prep_class_bitwise_copy_operand | `source_operand->variant.expression` | `result_con->expr = source_operand->variant.expression;` |
| walk_entry.h:784 | walk_entry_and_subtree | (walker rewrites the pointer: same node) | `walk_ptr_not_needed(eptr->expr, an_expr_node_ptr, iek_expr_node);` |

## a_constant::expr (address taken): 4 lines

| site | function | assigned | statement |
|---|---|---|---|
| declarator.c:5244 | array_declarator | `(address)` | `make_bound_expr_referenceable_from_file_scope(&il_constant->expr, *new_type_ptr, FALSE);` |
| expr.c:54752 [stock only] | prep_nontype_template_argument_initializer | `(address)` | `epp = &operand->variant.constant.expr;` |
| expr.c:58290 | scan_case_label_constant | `(address)` | `add_cast_to_node( &case_con->expr, switch_type, FALSE, FALSE, TRUE, FALSE, FALSE, &label_position);` |
| exprutil.c:10788 | cast_operand_full | `(address)` | `add_cast_to_node(&local_con->expr, new_type, FALSE, FALSE, is_implicit_cast, is_reinterpret_cast, reinterpret_semantics, err_pos);` |

## a_constant::local_expr_ref (assignment): 7 lines

| site | function | assigned | statement |
|---|---|---|---|
| il.c:6300 | copy_constant | `FALSE` | `to->local_expr_ref = FALSE;` |
| il.c:15061 | make_local_expr_node_ref | `TRUE` | `((a_constant_ptr)referrer)->local_expr_ref = TRUE;` |
| il_alloc.c:983 | clear_constant | `FALSE` | `cp->local_expr_ref = FALSE;` |
| il_to_str.c:588 | form_a_template_arg | `FALSE` | `con->local_expr_ref = FALSE;` |
| il_to_str.c:608 [stock only] | form_a_template_arg | `FALSE` | `con->local_expr_ref = FALSE;` |
| il_to_str.c:637 | form_a_template_arg | `FALSE` | `con->local_expr_ref = FALSE;` |
| il_to_str.c:700 | form_a_template_arg | `saved_local_expr_ref` | `con->local_expr_ref = saved_local_expr_ref;` |

## nested structs of a_constant: `expr` (assignment): 28 lines

| site | function | assigned | statement |
|---|---|---|---|
| expr.c:15442 | scan_sizeof_operator | `make_node_from_operand(&operand)` | `constant->variant.template_param.variant.templ_sizeof.expr = make_node_from_operand(&operand);` |
| expr.c:15747 | scan_alignof_operator | `make_node_from_operand(&operand)` | `constant->variant.template_param.variant.templ_sizeof.expr = make_node_from_operand(&operand);` |
| expr.c:20457 | scan_noexcept_operator | `operand_expr` | `result_constant->variant.template_param.variant.templ_sizeof.expr = operand_expr;` |
| expr.c:20712 | make_typeid_operand | `typeid_expr` | `typeid_con->variant.template_param.variant.templ_sizeof.expr = typeid_expr;` |
| expr.c:21961 | scan_uuidof_operator | `make_node_from_operand(&operand)` | `uuidof_con->variant.template_param.variant.templ_sizeof.expr = make_node_from_operand(&operand);` |
| expr.c:54710 | do_fs_constant_fixup | `NULL` | `cp->variant.template_param.variant.expr = NULL;` |
| exprutil.c:8298 | copy_constant_for_operand | `expr_node_from_tpck_expression(src_constant)` | `dst_constant->variant.template_param.variant.expr = expr_node_from_tpck_expression(src_constant);` |
| folding.c:183 | make_template_param_expr_constant | `node` | `con->variant.template_param.variant.expr = node;` |
| folding.c:8118 | fold_offsetof | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:8250 | fold_is_convertible_to | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:8398 | fold_is_invocable | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:8465 | fold_is_constructible | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:8528 | fold_is_destructible | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:8578 | fold_is_assignable | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:9458 | fold_unary_type_trait_helper | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:10190 | fold_types_compatible | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:10241 | fold_is_same | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:10285 | fold_edg_is_deducible | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:10755 | fold_array_intrinsic | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| folding.c:10827 | fold_synthesizes_from_spaceship | `expr` | `constant->variant.template_param.variant.expr = expr;` |
| il.c:6966 | i_copy_constant_full | `new_expr` | `new_constant->variant.template_param.variant.expr = new_expr;` |
| il.c:7027 | i_copy_constant_full | `new_expr` | `new_constant->variant.template_param.variant.templ_sizeof.expr = new_expr;` |
| il.c:23112 | copy_template_param_con | `expr` | `constant->variant.template_param.variant.templ_sizeof.expr = expr;` |
| il.c:23715 | increment_template_dependent_enum_constant | `make_operator_node((an_expr_operator_kind)eok_add, con->type, operands)` | `con->variant.template_param.variant.expr = make_operator_node((an_expr_operator_kind)eok_add, con->type, operands);` |
| il_alloc.c:734 | set_template_param_constant_kind | `NULL` | `cp->variant.template_param.variant.expr = NULL;` |
| il_alloc.c:765 | set_template_param_constant_kind | `NULL` | `cp->variant.template_param.variant.templ_sizeof.expr = NULL;` |
| walk_entry.h:978 | walk_entry_and_subtree | (walker rewrites the pointer: same node) | `walk_ptr(eptr->variant.template_param.variant.expr, an_expr_node_ptr, iek_expr_node);` |
| walk_entry.h:1013 | walk_entry_and_subtree | (walker rewrites the pointer: same node) | `walk_ptr( eptr->variant.template_param.variant.templ_sizeof.expr, an_expr_node_ptr, iek_expr_node);` |

## nested: `expr` (address taken): 6 lines

| site | function | assigned | statement |
|---|---|---|---|
| declarator.c:5202 | array_declarator | `(address)` | `make_bound_expr_referenceable_from_file_scope( &il_constant->variant.template_param.variant.expr, *new_type_ptr, TRUE);` |
| declarator.c:5207 | array_declarator | `(address)` | `make_bound_expr_referenceable_from_file_scope( &il_constant->variant.template_param.variant.templ_sizeof.expr, *new_type_ptr, TRUE);` |
| il.c:5722 | fix_memory_region_problems_in_copied_constant | `(address)` | `expr = &cp->variant.template_param.variant.expr;` |
| il.c:5724 | fix_memory_region_problems_in_copied_constant | `(address)` | `expr = &cp->variant.template_param.variant.templ_sizeof.expr;` |
| il_to_str.c:3881 | form_array_declarator | `(address)` | `expr_ptr = &constant->variant.template_param.variant.expr;` |
| il_to_str.c:3888 | form_array_declarator | `(address)` | `expr_ptr = &constant ->variant.template_param.variant.templ_sizeof.expr;` |

## nested: `local_expr_ref` (assignment): 6 lines

| site | function | assigned | statement |
|---|---|---|---|
| exprutil.c:8300 | copy_constant_for_operand | `FALSE` | `dst_constant->variant.template_param.local_expr_ref = FALSE;` |
| il.c:6945 | i_copy_constant_full | `FALSE` | `new_constant->variant.template_param.local_expr_ref = FALSE;` |
| il.c:7004 | i_copy_constant_full | `FALSE` | `new_constant->variant.template_param.local_expr_ref = FALSE;` |
| il.c:15023 | make_local_expr_node_ref | `TRUE` | `((a_constant_ptr)referrer)->variant.template_param.local_expr_ref = TRUE;` |
| il.c:15048 | make_local_expr_node_ref | `TRUE` | `((a_constant_ptr)referrer)->variant.template_param.local_expr_ref = TRUE;` |
| il_alloc.c:725 | set_template_param_constant_kind | `FALSE` | `cp->variant.template_param.local_expr_ref = FALSE;` |

