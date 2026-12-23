// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R7 advisor (a): literal subscripts in range, a null element among them: as a value, a callee and under `!= NULL`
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

static unop const ct[3] = {inc, dec, NULL};

int use(int x)
{
  unop p = ct[2];
  CERASTES_CHECK(p == NULL);
  int r = ct[0](x);
  if (ct[1] != NULL)
  {
    r = ct[1](r);
  }
  if (ct[2] != NULL || p != NULL)
  {
    r = 0;
  }
  return r;
}
