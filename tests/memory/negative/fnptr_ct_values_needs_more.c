// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_values.c
// Pins: record 0076 items 2, 5: the caller learns the type's `ensures` (`x < 100`), not the only implementer's (`x < 50`): a claim of `x < 50` fails at the `check`
#include <cerastes.h>
#include <stddef.h>

typedef bool int_predicate(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, !r || x < 100);

bool below_fifty(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == (x < 50))
{
  return x < 50;
}

bool probe(int_predicate *p, int x)
    CERASTES_REQUIRES(p != NULL && x >= 0)
{
  bool b = p(x);
  CERASTES_CHECK(!b || x < 50);  // <- here
  return b;
}

void use(int x)
    CERASTES_REQUIRES(x >= 0)
{
  probe(below_fifty, x);
}
