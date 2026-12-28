// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/scalar/constant_written_forms.c
// Pins: record 0084 C1 (g) and M2, question 2012: `__func__` straight after a string literal, and a literal with the same bytes (`"c5"` in `c5`): the computed string takes no
// mark from the token before it, and the shared one holds none (fail closed; the compilers agree on each value)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

int c1(void) CERASTES_ENSURES(r, r == 99) { return __func__[0]; }  // <- here
int c2(void) CERASTES_ENSURES(r, r == 2) { return (int)__builtin_strlen(__func__); }  // <- here
int c3(void) CERASTES_ENSURES(r, r == 99) { return __builtin_FUNCTION()[0]; }  // <- here
int c4(void) CERASTES_ENSURES(r, r == 219) { return "xy"[0] + __func__[0]; }  // <- here
int c5(void) CERASTES_ENSURES(r, r == 198) { return "c5"[0] + __func__[0]; }  // <- here
