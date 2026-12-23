// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_static_array.c
// Pins: record 0076 item 8: after a call through any pointer the `static` locals of every escaped function are unknown: a `static` local array
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int owner(int (*p)(int))
    CERASTES_REQUIRES(p != NULL)
{
  static int a[2] = {0, 0};
  a[0] = 5;
  p(1);
  CERASTES_CHECK(a[0] == 5);  // <- here
  return a[0];
}
