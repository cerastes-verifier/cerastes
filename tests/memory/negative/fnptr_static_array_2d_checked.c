// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_static_array_2d.c
// Pins: record 0076 item 8: after a call through any pointer the `static` locals of every escaped function are unknown: a `static` two-dimensional array
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int owner(int (*p)(int))
    CERASTES_REQUIRES(p != NULL)
{
  static int a[2][3] = {{0, 0, 0}, {0, 0, 0}};
  a[1][2] = 5;
  p(1);
  CERASTES_CHECK(a[1][2] == 5);  // <- here
  return a[1][2];
}
