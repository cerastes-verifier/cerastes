// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_result_range.c
// Pins: record 0076 item 2, 6: one below the type's bound does not hold
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

unsigned char seven(void)
{
  return 7;
}

int read(void)
{
  unsigned char (*f)(void) = seven;
  unsigned char r = f();
  CERASTES_CHECK(r < 255);  // <- here
  return r;
}
