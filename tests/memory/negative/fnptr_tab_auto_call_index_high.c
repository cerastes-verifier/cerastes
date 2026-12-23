// expect: error out-of-bounds @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_auto_call.c
// Pins: R4: off by one above: the index may be 3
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

int use(int x, int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
{
  unop t[3] = {inc, dec, neg};
  int a = t[0](x);
  int b = (*t[1])(x);
  int c = t[i](x);  // <- here
  return (a > 0) + (b > 0) + (c > 0) > 1;
}
