// expect: error postcondition @ L16
// expect: error postcondition @ L23
// mode: c23, c++20
// twin: tests/scalar/array_bound_sizeof_everyday.c
// Pins: record 0084 C4: the bound has the value of the operand: a claim of another size is false
#include <cerastes.h>

long g;
int i;

int of_an_object_of_the_file(void)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] char b[sizeof g];
  // the value is 8
  return (int)sizeof b;  // <- here
}

int of_arithmetic(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] char b[sizeof(i + 1)];
  return (int)sizeof b;  // <- here
}
