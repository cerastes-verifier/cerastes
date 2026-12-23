// expect: error out-of-bounds @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_loop.c
// Pins: R7: the loop runs one element past the table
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

static unop const table[3] = {inc, dec, neg};

int run(int x)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i <= 3)
  {
    x = table[i](x);  // <- here
    i++;
  }
  return x;
}
