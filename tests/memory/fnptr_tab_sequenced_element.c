// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R4: an argument that changes the called element is run before the call reads it
// Pre-registered from record 0076 items 10 and 11 against snapshot p1's first results (M4.7 session 5): an outcome is a prediction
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

static int step(unop *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t) && *t != NULL)
{
  *t = dec;
  return 1;
}

int use(void)
{
  unop t[2] = {inc, dec};
  int k = step(&t[0]);
  return t[0](k) > 0;
}
