// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: frontend-warning std_alignof_with_expr_arg @ L26
// c-only: `_Generic` and `__builtin_choose_expr` are C
// twin: tests/scalar/sizeof_operand_types_c.c
// Pins: record 0084 C7 "Never" and (ii), question 2026: a selection, a `__builtin_choose_expr`, a comma, a bit-field (a library structure's), a result of type `void`, a function type, an `_Atomic` type and `_Alignof` of an expression are not on the list. Each claim is the
// front end's own, so only the refusal fails the test
#include <netinet/ip.h>
#include <cerastes.h>

unsigned long of_a_generic_over_an_int(int x) CERASTES_ENSURES(r, r == 4) { return sizeof(_Generic(x, int: 1, default: 2L)); }  // <- here
unsigned long of_a_generic_over_a_bit_field(void) CERASTES_ENSURES(r, r == 4) { return sizeof(_Generic(((struct iphdr*)0)->ihl, unsigned int: (int)0, default: (long)0)); }  // <- here
unsigned long of_a_choose_expr(void) CERASTES_ENSURES(r, r == 4) { return sizeof(__builtin_choose_expr(1, 1, 2L)); }  // <- here
unsigned long of_a_comma(int x) CERASTES_ENSURES(r, r == 4) { return sizeof((void)0, x); }  // <- here
unsigned long of_a_library_bit_field(void) CERASTES_ENSURES(r, r == 4) { return sizeof(((struct iphdr*)0)->ihl + 0); }  // <- here
unsigned long of_a_void_result(void) CERASTES_ENSURES(r, r == 1) { return sizeof(*(void*)0); }  // <- here
unsigned long of_a_function_type(void) CERASTES_ENSURES(r, r == 1) { return sizeof(of_a_void_result); }  // <- here
unsigned long of_an_atomic(void) CERASTES_ENSURES(r, r == 4) { return sizeof(*(_Atomic int*)0); }  // <- here
unsigned long of_an_alignment_of_an_expression(int x) CERASTES_ENSURES(r, r == 4) { return _Alignof(x); }  // <- here
