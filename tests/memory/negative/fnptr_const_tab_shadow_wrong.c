// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_shadow.c
// Pins: R7 advisor (b): the shadowed table's value claimed inside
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

static unop const t[2] = {inc, inc};

int outer(void)
{
  CERASTES_CHECK(t[0] == inc);
  return t[1](1);
}

int inner(void)
{
  static unop const t[2] = {dec, dec};
  CERASTES_CHECK(t[0] == inc);  // <- here
  return t[1](1);
}
