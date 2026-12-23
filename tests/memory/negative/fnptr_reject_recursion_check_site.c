// expect: rejected cerastes-function_pointer_recursion @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_no_cycle.c
// Pins: record 0076 item 7: the only conversion that closes the cycle stands in a `check`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int back(int x);

int go(int (*p)(int), int x)
    CERASTES_REQUIRES(p != NULL)
{
  CERASTES_CHECK(p == back || p != back);  // <- here
  return p(x);
}

int back(int x)
{
  int (*q)(int) = NULL;
  return x > 0 ? go(q, x - 1) : 0;
}
