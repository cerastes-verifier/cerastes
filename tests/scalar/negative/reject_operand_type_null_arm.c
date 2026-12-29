// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// expect: frontend-warning expr_has_no_effect @ L16
// c-only: a computed `(void*)` null pointer constant is a C spelling
// twin: tests/scalar/sizeof_operand_types_c.c
// Pins: record 0084 C7 (iv), question 2026: an arm of `?:` that only the front end takes for a null pointer constant is refused under `sizeof`: it makes the type `int*` there and `void*` for gcc 16 and clang 21
// (`sizeof(*(1 ? (void*)(0 && a) : p))` is 4 here and 1 in both binaries). Each claim is the front end's own, so only the refusal fails the test
#include <cerastes.h>

unsigned long of_and(int a, int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(0 && a) : p)); }  // <- here
unsigned long of_a_conditional(int a, int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(0 ? a : 0) : p)); }  // <- here
unsigned long of_a_void_comma(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)((void)0, 0) : p)); }  // <- here
unsigned long of_a_comma(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(0, 0) : p)); }  // <- here
unsigned long of_a_float_cast(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(int)(float)0 : p)); }  // <- here
