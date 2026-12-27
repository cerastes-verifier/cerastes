// expect: rejected cerastes-unsupported_expression @ L8
// c-only: the initializer is a compound literal
// twin: tests/scalar/constant_written_forms.c
// Pins: record 0084 D3 (iv): the compound literal of static storage holds no mark, by choice (and (g) excludes a compound literal)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

int m5(void) CERASTES_ENSURES(r, r == 20) { static const int q = (int){20}; return q; }  // <- here
