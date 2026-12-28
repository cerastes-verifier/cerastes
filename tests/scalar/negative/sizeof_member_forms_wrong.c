// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/scalar/sizeof_member_forms.c
// Pins: the size of an `int` member is 4, not 8: the size is read
#include <cerastes.h>

struct S { char c; int m; };

unsigned long through_a_pointer(void)
    CERASTES_ENSURES(r, r == 8)
{
  return sizeof(((struct S*)0)->m);  // <- here
}
