// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R8: a table of functions that call nothing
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

static int leaf(int x)
{
  return x;
}

static int walk(int n)
    CERASTES_REQUIRES(n >= 0)
{
  unop t[3] = {inc, dec, leaf};
  return n > 0 ? t[2](n - 1) : t[0](n);
}

int main(void)
{
  return walk(3) == 2;
}
