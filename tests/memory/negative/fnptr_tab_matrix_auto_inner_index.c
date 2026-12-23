// expect: error out-of-bounds @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_matrix_auto.c
// Pins: D1: the inner index may be 3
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

int step(int s, int e, int x)
    CERASTES_REQUIRES(0 <= s && s < 2 && 0 <= e && e <= 3)
{
  unop t[2][3] = {{inc, dec, neg}, {neg, inc, dec}};
  t[1][0] = inc;
  CERASTES_CHECK(t[1][0] == inc && t[0][1] == dec);
  return t[s][e](x) > 0;  // <- here
}
