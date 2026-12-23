// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a `static` array of structures of an escaped function, in a unit with a function type: the owner still holds it after a call through a pointer and writes it again
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct P
{
  int x;
};

int owner(int (*p)(int))
    CERASTES_REQUIRES(p != NULL)
{
  static struct P t[2] = {{1}, {2}};
  t[1].x = 5;
  p(1);
  t[1].x = 6;
  CERASTES_CHECK(t[1].x == 6);
  return t[1].x;
}
