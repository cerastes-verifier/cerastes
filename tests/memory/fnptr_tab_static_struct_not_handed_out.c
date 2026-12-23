// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R8: a `static` structure with a table that nobody hands out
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
  return s.n > 0 && s.tab[1] != NULL;
}
