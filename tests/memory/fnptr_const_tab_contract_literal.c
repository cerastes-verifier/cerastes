// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R7 advisor (a): a contract whose whole clause reads an element at a literal index reads the cell (no folding)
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

static unop const ct[3] = {inc, dec, NULL};

int use(int x)
    CERASTES_REQUIRES(ct[0] != NULL)
{
  return ct[0](x);
}

int main(void)
{
  return use(5) == 0;
}
