// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R9: a result without an `ensures`, tested before the call; arms of `?:` convert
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

static unop pick(int k)
{
  return k > 0 ? inc : k < 0 ? dec : NULL;
}

int use(int k)
{
  unop p = pick(k);
  if (p != NULL)
  {
    return p(1);
  }
  return 0;
}
