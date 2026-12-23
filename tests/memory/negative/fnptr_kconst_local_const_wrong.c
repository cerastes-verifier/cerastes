// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local_const.c
// Pins: 749 advisor (g): the wrong element claimed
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

static unop const table[2] = {inc, dec};

int use(int x)
{
  unop const *const p = table;
  CERASTES_CHECK(p[1] == inc);  // <- here
  return p[1](x);
}
