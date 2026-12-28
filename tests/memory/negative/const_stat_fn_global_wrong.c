// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_fn_global.c
// Pins: the value row of a function pointer's block: `hook` claimed not to be `inc`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int (*const hook)(int) = inc;

int main(void)
{
  CERASTES_CHECK(hook != inc);  // <- here
  return hook(1) > 0;
}
