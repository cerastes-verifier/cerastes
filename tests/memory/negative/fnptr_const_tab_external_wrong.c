// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_external.c
// Pins: R7: the wrong function claimed in `main`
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

unop const gtab[2] = {inc, dec};

int call(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  return gtab[i](x);
}

int main(void)
{
  CERASTES_CHECK(gtab[0] == dec);  // <- here
  return call(1, 5) == 4;
}
