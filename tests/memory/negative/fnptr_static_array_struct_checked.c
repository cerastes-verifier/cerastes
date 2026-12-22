// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_static_array_struct.c
// Pins: record 0076 item 8: after a call through any pointer the `static` locals of every escaped function are unknown: a `static` array of structures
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
  CERASTES_CHECK(t[1].x == 5);  // <- here
  return t[1].x;
}
