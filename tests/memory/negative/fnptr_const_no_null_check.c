// expect: error null-dereference @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_const.c
// Pins: record 0076 item 2, 6: a call through a `const` parameter has the `fp != NULL` row
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int apply(int (*const f)(int), int x)
{
  return f(x);  // <- here
}
