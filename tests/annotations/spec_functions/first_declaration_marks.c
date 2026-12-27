// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0007, amendment of 2026-12-26: a `predicate` or `pure` mark stands on the first declaration; later declarations and the definition may repeat it or leave it out, and the functions stay what the first one said (`use` folds and unfolds `small`, and its ensures applies `twice`)
// Pre-registered from record 0007 before the run: verifies
#include <cerastes.h>

struct cell {
  int n;
};

CERASTES_PREDICATE bool small(struct cell *c);
bool small(struct cell *c);
CERASTES_PREDICATE bool small(struct cell *c);
bool small(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int twice(int x)
    CERASTES_REQUIRES(0 <= x && x < 100);
int twice(int x);
CERASTES_PURE int twice(int x);
int twice(int x)
{
  return x + x;
}

int use(struct cell *c, int x)
    CERASTES_REQUIRES(small(c) && 0 <= x && x < 100)
    CERASTES_ENSURES(r, small(c) && r == twice(x))
{
  CERASTES_UNFOLD(small(c));
  c->n = x;
  CERASTES_FOLD(small(c));
  return x + x;
}
