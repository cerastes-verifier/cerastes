// expect: verified
// expect: native-ok
// mode: c23, c++20
// The predicate, a getter and `cerastes_old_value` compile with any C or C++ compiler: the contracts vanish and `cerastes_unfolding(P, e)` is `e`.
// tag::source[]
#include <cerastes.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_value(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

void cell_inc(struct cell *c)
    CERASTES_REQUIRES(cell(c) && cell_value(c) < 1000)
    CERASTES_ENSURES(cell(c) && cell_value(c) == cerastes_old_value(cell_value(c)) + 1)
{
  CERASTES_UNFOLD(cell(c));
  c->x += 1;
  CERASTES_FOLD(cell(c));
}
// end::source[]
