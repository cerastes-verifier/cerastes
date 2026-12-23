// expect: error function-type:precondition @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_two_types.c
// Pins: record 0076 item 5: the bad implementer of the second type is reported at its own conversion, the first type verifies
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

long positive(long x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

long use(int x)
{
  int (*p)(int) = inc;
  long (*q)(long) = positive;  // <- here
  int a = p(x);
  return q(a);
}
