| ptr_arith_add_after_free.c | c23, c++20 | error lifetime @ L17 [after_free] | ptr_arith_heap_one_past.c |
| ptr_arith_add_bounds.c | c23, c++20 | error out-of-bounds @ L22 [past_end]; error out-of-bounds @ L31 [before_start]; error out-of-bounds @ L40 [commuted_past_end]; error out-of-bounds @ L49 [member_past_end]; error out-of-bounds @ L58 [composed_past_end] | ptr_arith_add_array.c |
| ptr_arith_add_null.c | c23, c++20 | error null-dereference @ L10 [shift] | ptr_arith_null_param.c |
| ptr_arith_add_param_past.c | c23, c++20 | error out-of-bounds @ L16 [past_param]; error out-of-bounds @ L25 [row_past_end]; error out-of-bounds @ L34 [rows_past_end]; error out-of-bounds @ L43 [addr_of_deref_past_end] | ptr_arith_add_param.c |
| ptr_arith_deref_add_one_past.c | c23, c++20 | error out-of-bounds @ L12 [past] | ptr_arith_deref_forms.c |
| ptr_arith_deref_one_past_pointer.c | c23, c++20 | error permission @ L13 [past_q] | ptr_arith_deref_forms.c |
| ptr_arith_diff_two_objects.c | c23, c++20 | error pointer-comparison @ L13 [across]; error pointer-comparison @ L20 [dist] | ptr_arith_diff.c |
| ptr_arith_global_add_past_end.c | c23, c++20 | error out-of-bounds @ L13 [plus] | ptr_arith_global.c |
| ptr_arith_global_past_eq_other.cpp | c++20 | error pointer-comparison @ L13 [main] | global_unnamed_namespace.cpp |
| ptr_arith_member_past_eq_other.c | c23, c++20 | error pointer-comparison @ L17 [past_member] | ptr_arith_member_address.c |
| ptr_arith_order_two_objects.c | c23, c++20 | error pointer-comparison @ L18 [across]; error pointer-comparison @ L24 [members] | ptr_arith_order.c |
| ptr_arith_reject_int_minus_ptr.c | c23 | frontend-error expr_not_arithmetic @ L10 [minus] | ptr_arith_sub.c |
| ptr_arith_reject_int_minus_ptr.cpp | c++20 | frontend-error expr_not_arithmetic_or_unscoped_enum @ L10 [minus] | ptr_arith_sub.c |
| ptr_arith_reject_pointee.c | c23 | rejected cerastes-unsupported_expression @ L15 [void_add]; rejected cerastes-unsupported_expression @ L20 [void_diff]; rejected cerastes-unsupported_expression @ L25 [void_lt]; rejected cerastes-unsupported_expression @ L30 [fn_add] | ptr_arith_add_array.c |
| ptr_arith_reject_shapes.c | c23, c++20 | rejected cerastes-array_address_null_test @ L28 [truth]; rejected cerastes-array_address_null_test @ L36 [ne_null]; rejected cerastes-array_address_null_test @ L41 [not_plus]; rejected cerastes-return_local_address @ L47 [return_plus]; rejected cerastes-return_local_address @ L53 [return_addr_plus]; rejected cerastes-self_comparison @ L58 [self_eq]; rejected cerastes-self_comparison @ L63 [self_lt]; rejected cerastes-unsupported_expression @ L68 [lt_null]; rejected cerastes-unsupported_expression @ L73 [le_null]; rejected cerastes-unsupported_expression @ L78 [null_lt]; rejected cerastes-unsupported_expression @ L83 [lt_zero_cast]; rejected cerastes-unsupported_expression @ L90 [use_pure] | ptr_arith_add_array.c |
| ptr_arith_struct_elem_past_end.c | c23, c++20 | error out-of-bounds @ L17 [past_x] | ptr_arith_struct_elem.c |
| ptr_arith_sub_before_start.c | c23, c++20 | error out-of-bounds @ L15 [before]; error out-of-bounds @ L25 [before_unsigned] | ptr_arith_sub.c |