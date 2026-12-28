// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_type @ L18
// c-only: `_Generic` is C
// twin: tests/scalar/constant_written_forms.c
// Pins: record 0084 D and C1 (a), question 2013 (tables/f3): `_Generic` that selects an enumerator was handed on as the enumerator; the expression stays with the fork's 0044 and is judged
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

enum E { A = 1, B = 2 };

int g2(int n) CERASTES_ENSURES(r, r == 2) { return _Generic(n, int: B, default: A); }  // <- here

// the type of the controlling operand is as long as `__FILE__`, the path the command line spells
int h2(void) CERASTES_ENSURES(r, r == 2) { return _Generic((char (*)[sizeof(__FILE__)])0, char (*)[65]: B, default: A); }  // <- here

int in_a_bound(void) CERASTES_ENSURES(r, r == 2) { [[maybe_unused]] int a[_Generic(0, int: B, default: A)] = {0}; return (int)(sizeof a / sizeof a[0]); }  // <- here
