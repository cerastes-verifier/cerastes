// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_static_struct_not_handed_out.c
// Pins: R8: the table is unknown after the declared-only call
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops
{
  unop_fn *tab[2];
  int n;
};

unop_fn **get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int tick(void)
{
  static struct ops s;
  s.tab[0] = inc;
  unop_fn **q = get();
  if (q != NULL)
  {
    CERASTES_CHECK(q != &s.tab[0]);
    *q = inc;
  }
  CERASTES_CHECK(s.tab[0] == inc);  // <- here
  return s.n > 0 && s.tab[1] != NULL;
}
