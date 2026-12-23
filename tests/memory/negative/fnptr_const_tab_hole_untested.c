// expect: error null-dereference @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_hole.c
// Pins: R7: a hole not tested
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

static unop const table[3] = {inc, NULL, dec};

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  return table[i](x);  // <- here
}
