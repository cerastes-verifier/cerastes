// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R9: a measured recursion that returns a function pointer
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static unop pick(unsigned k)
    CERASTES_DECREASES(k)
    CERASTES_ENSURES(r, r == inc)
{
  if (k == 0U)
  {
    return inc;
  }
  return pick(k - 1U);
}

int use(int x)
{
  return pick(3U)(x);
}
