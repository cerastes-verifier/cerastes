// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L13
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 C1 (g) and record 0084's "bytes of a function's name": the last gate passes over the function-name variable, and no reader accepts a value by that clause (tables/to p6, p7, p8, p10)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

unsigned long b1() CERASTES_ENSURES(r, r >= 0) { const char *p = __PRETTY_FUNCTION__; return p[9] == 0 ? 0 : 18; }  // <- here
unsigned long b2() CERASTES_ENSURES(r, r >= 0) { return __PRETTY_FUNCTION__[9] == (char)102 ? 18 : 0; }  // <- here
unsigned long b3() CERASTES_ENSURES(r, r >= 0) { return __builtin_strlen(__PRETTY_FUNCTION__) + 1; }  // <- here
unsigned long b4() CERASTES_ENSURES(r, r >= 0) { const char *p = __builtin_FUNCTION(); return p[0] == (char)98 ? 18 : 0; }  // <- here
