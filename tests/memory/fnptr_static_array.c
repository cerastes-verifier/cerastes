// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a `static` local array of an escaped function, in a unit with a function type: the owner still holds it after a call through a pointer and writes it again
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int owner(int (*p)(int))
    CERASTES_REQUIRES(p != NULL)
{
  static int a[2] = {0, 0};
  a[0] = 5;
  p(1);
  a[0] = 6;
  CERASTES_CHECK(a[0] == 6);
  return a[0];
}
