// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R4: the callee's index taken before the argument changes it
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

int use(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  unop t[2] = {inc, dec};
  int j = i++;
  return t[j](i) > 0;
}
