// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_fn_global.c
// Pins: the value row of a function pointer leaf: `table.cb` is claimed not to be `inc`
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

static const struct ops table = {inc, 0};

int main(void)
{
  CERASTES_CHECK(table.cb != inc);  // <- here
  return table.cb(1) + table.k;
}
