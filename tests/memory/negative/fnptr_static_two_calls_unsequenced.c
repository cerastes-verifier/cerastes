// expect: error unsequenced @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_static_two_calls.c
// Pins: record 0076 item 8, 0041 item 12, 0039 item 4: `p(x)` may call `g`: two memory calls on the cell of `g`'s `static` local in one expression (an error at the later call, not a rejection)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int g(int y)
{
  static int n = 0;
  n = y;
  return n;
}

int sum(int (*p)(int), int x)
    CERASTES_REQUIRES(p != NULL)
{
  return p(x) < g(x);  // <- here
}
