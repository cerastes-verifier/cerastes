// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_static_internal.c
// Pins: record 0076 item 8: an exported function, converted nowhere, is escaped: after a call through a pointer its `static` local is unknown (another unit's function may call it again)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int cb(int x, int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  static int n = 0;
  n = x;
  f(x);
  CERASTES_CHECK(n == x);  // <- here
  return n;
}
