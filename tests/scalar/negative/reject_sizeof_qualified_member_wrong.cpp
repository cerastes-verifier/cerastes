// expect: rejected cerastes-unsupported_expression @ L12
// twin: tests/scalar/sizeof_member_forms.c
// Pins: record 0084, `sizeof(S::m)` (C++) is refused: the front end keeps no expression for the operand, so no positive sign shows what was written. Write
// `sizeof(((S*)0)->m)` or `sizeof(s.m)`. The claim is the value the compilers give, so only the refusal fails the test
#include <cerastes.h>

struct S { char c; int m; };

unsigned long of_a_member()
    CERASTES_ENSURES(r, r == 4)
{
  return sizeof(S::m);  // <- here
}
