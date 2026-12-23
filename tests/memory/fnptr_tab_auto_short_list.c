// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R2 R4: a short initializer list leaves null elements, tested before the call
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int use(int x, int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  unop t[3] = {inc, dec};
  if (t[i] != NULL)
  {
    return t[i](x) > 0;
  }
  return 0;
}
