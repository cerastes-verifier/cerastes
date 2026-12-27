// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084: the two ways to write the size of a member that stay accepted, through a null pointer and through an object. The twin claims a wrong size.
#include <cerastes.h>

struct S { char c; int m; };

unsigned long through_a_pointer(void)
    CERASTES_ENSURES(r, r == 4)
{
  return sizeof(((struct S*)0)->m);
}

unsigned long through_an_object(void)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] struct S s = {'a', 1};
  return sizeof(s.m);
}
