// expect: error out-of-bounds @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_symbolic.c
// Pins: R7: the index may be 3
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

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i <= 3)
{
  return table[i](x);  // <- here
}

int main(void)
{
  return use(2, 5) == -5 && table[0](1) == 2;
}
