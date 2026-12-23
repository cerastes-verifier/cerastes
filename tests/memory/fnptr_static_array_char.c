// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a `static` character array with a string initializer of an escaped function, in a unit with a function type: the owner still holds it after a call through a pointer and writes it again
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int owner(int (*p)(int))
    CERASTES_REQUIRES(p != NULL)
{
  static char buf[4] = "abc";
  buf[1] = 'x';
  p(1);
  buf[1] = 'y';
  CERASTES_CHECK(buf[1] == 'y');
  return buf[1];
}
