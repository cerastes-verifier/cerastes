// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/scalar/const_struct_copy_negative_member.c
// Pins: record 0084 C1 (e): the copy's member is read, so a claim of -2 for the -1 of the list fails
#include <cerastes.h>

struct S { int x; int y; };

int of_a_function(void)
    CERASTES_ENSURES(r, r == -2)
{
  const struct S u = {-1, 2};
  struct S t = u;
  return t.x;  // <- here
}
