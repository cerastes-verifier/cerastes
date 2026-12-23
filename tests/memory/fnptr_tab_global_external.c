// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R1 R2: an external table holds unknown values: each call is behind a test
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

unop gops[2];

int fire(int i, int x)
    CERASTES_REQUIRES(cerastes_reads(gops) && 0 <= i && i < 2)
    CERASTES_ENSURES(cerastes_reads(gops))
{
  if (gops[i] != NULL)
  {
    return gops[i](x);
  }
  return x;
}

void set(void)
    CERASTES_REQUIRES(cerastes_owns(gops))
    CERASTES_ENSURES(cerastes_owns(gops))
{
  gops[0] = inc;
}
