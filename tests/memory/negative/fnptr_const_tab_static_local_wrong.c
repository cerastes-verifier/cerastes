// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_static_local.c
// Pins: R7: the wrong function claimed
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

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  static unop const t[2] = {inc, dec};
  CERASTES_CHECK(t[0] == dec);  // <- here
  return t[i](x);
}
