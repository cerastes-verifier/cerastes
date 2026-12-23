// expect: error null-dereference @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_static_local.c
// Pins: R2: a `static` local table's element is called without a test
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

int apply(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  static unop t[2] = {inc, dec};
  return t[i](x);  // <- here
}
