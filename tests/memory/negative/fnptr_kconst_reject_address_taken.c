// expect: rejected cerastes-unsupported_type @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
// Pins: 749: a local `K *const *` whose address is taken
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

int use(void)
{
  unop const *p = table; unop const **pp = &p;  // <- here
  return pp != NULL;
}
