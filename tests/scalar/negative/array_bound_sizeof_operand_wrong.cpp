// expect: error out-of-bounds @ L12
// expect: error postcondition @ L21
// expect: error out-of-bounds @ L27
// twin: tests/scalar/array_bound_sizeof_operand.cpp
// Pins: record 0084 C4, question 2002: the twin: the bound of a `sizeof` operand that holds a braced temporary or a member of one has its value: an index one past it is out of bounds, a claim of one element more is false
#include <cerastes.h>
struct P { int x; int y[3]; };

int of_a_braced_temporary()
{
  int b[sizeof(P {}) / 4] = {};
  int i = 4; b[i] = 1;  // <- here
  return b[0];
}

int of_a_member_of_a_temporary()
    CERASTES_ENSURES(r, r == 6)
{
  int b[sizeof(P().x) + 1u] = {};
  b[4] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];  // <- here
}

int of_an_array_member_of_a_temporary()
{
  int b[sizeof(P {}.y) / 4] = {};
  int i = 3; b[i] = 1;  // <- here
  return b[0];
}
