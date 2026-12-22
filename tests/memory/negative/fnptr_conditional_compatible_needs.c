// expect: error function-type:precondition @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_conditional_compatible.c
// Pins: record 0076 item 4, 5: the arm under the front end's cast is read as `keep`, which needs `x > 0`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int keep(const int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int choose(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : keep;  // <- here
  int (*q)(int) = c != 0 ? keep : inc;
  CERASTES_CHECK(p == inc || p == keep);
  CERASTES_CHECK(q == inc || q == keep);
  int a = p(x);
  return q(a);
}
