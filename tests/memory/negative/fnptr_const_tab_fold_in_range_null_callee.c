// expect: error null-dereference @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_fold_in_range.c
// Pins: R7 advisor (a): the folded null element called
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

static unop const ct[3] = {inc, dec, NULL};

int use(int x)
{
  unop p = ct[2];
  CERASTES_CHECK(p == NULL);
  int r = ct[2](x);  // <- here
  if (ct[1] != NULL)
  {
    r = ct[1](r);
  }
  if (ct[2] != NULL || p != NULL)
  {
    r = 0;
  }
  return r;
}
