// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R2 R4: an automatic table without an initializer, filled element by element, then read and called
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
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  unop t[2];
  t[0] = inc;
  t[1] = dec;
  unop p = t[i];
  return p(x) > 0;
}
