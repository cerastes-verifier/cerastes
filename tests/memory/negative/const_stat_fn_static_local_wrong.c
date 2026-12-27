// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/const_stat_fn_static_local.c
// Pins: the value row of a `static const` function-pointer local's block: `p` claimed not to be `inc`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  static int (*const p)(int) = inc;
  CERASTES_CHECK(p != inc);  // <- here
  return p(1);
}
