// expect: error postcondition @ L29
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_fn_local.c
// Pins: the value of the `int` member beside the callback: `with_static` claims 1
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int automatic(void)
{
  const struct ops a = {inc, 0};
  return a.k;
}

int with_static(void)
    CERASTES_ENSURES(r, r == 1)
{
  static const struct ops b = {inc, 0};
  return b.k;  // <- here
}
