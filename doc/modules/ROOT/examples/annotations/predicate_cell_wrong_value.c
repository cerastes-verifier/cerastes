// expect: error postcondition @ L30
// mode: c23, c++20
// The same function with a wrong value in its `ensures`: the getter says what the cell holds, so v + 1 is not.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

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

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && v < 1000)
    CERASTES_ENSURES(cell(c) && cell_value(c) == v + 1)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}
// end::source[]
