// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
// Pins: 749: the wrong element claimed through the local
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

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  unop const *p = table;
  CERASTES_CHECK(p[1] == inc);  // <- here
  if (p[i] != NULL)
  {
    return p[i](x);
  }
  return x;
}
