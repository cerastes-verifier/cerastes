// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R9: an `ensures` that names the possible functions: the result is not null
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
    CERASTES_ENSURES(r, r == inc || r == dec)
{
  return k > 0 ? inc : dec;
}

int use(int k, int x)
{
  unop p = pick(k);
  CERASTES_CHECK(p == inc || p == dec);
  return p(x);
}
