// expect: verified
// expect: native-ok
// Pins: record 0084 C4, question 2002: in a `sizeof` operand inside an array bound a braced temporary and a member of a temporary are accepted, as they are outside a bound, and the bound has the compilers' value (`j29` and `j31` of M5b's pin move, Audit K note 5). The twin: negative/array_bound_sizeof_operand_wrong.cpp
#include <cerastes.h>
struct P { int x; int y[3]; };

int of_a_braced_temporary()
    CERASTES_ENSURES(r, r == 4)
{
  int b[sizeof(P {}) / 4] = {};
  b[3] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];
}

int of_a_member_of_a_temporary()
    CERASTES_ENSURES(r, r == 5)
{
  int b[sizeof(P().x) + 1u] = {};
  b[4] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];
}

int of_an_array_member_of_a_temporary()
    CERASTES_ENSURES(r, r == 3)
{
  int b[sizeof(P {}.y) / 4] = {};
  b[2] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];
}
