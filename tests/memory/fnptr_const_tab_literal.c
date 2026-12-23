// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R7: a `const` table called at literal indices; its elements are known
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

static int neg(int x)
{
  return x > INT_MIN ? -x : x;
}

static unop const table[3] = {inc, dec, neg};

int use(int x)
{
  CERASTES_CHECK(table[1] == dec && table[2] == neg);
  int a = table[1](x);
  int b = table[2](x);
  return a > b;
}
