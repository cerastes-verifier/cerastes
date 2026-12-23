// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_static_array_char.c
// Pins: record 0076 item 8: after a call through any pointer the `static` locals of every escaped function are unknown: a `static` character array with a string initializer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int owner(int (*p)(int))
    CERASTES_REQUIRES(p != NULL)
{
  static char buf[4] = "abc";
  buf[1] = 'x';
  p(1);
  CERASTES_CHECK(buf[1] == 'x');  // <- here
  return buf[1];
}
