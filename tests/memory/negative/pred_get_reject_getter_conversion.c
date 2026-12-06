// expect: rejected cerastes-pure_function @ L21
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (fail closed, a new home beyond the plan's section 1): a getter whose value is wrapped by a conversion that is no plain cast (an `int` leaf returned as a `bool`)
// Pre-registered from record 0069 item 8 and edg-backend report 4, before any run; rejected: `pure_function` at the `return` (the report lists it as refused by shape)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE bool nonzero(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);  // <- here
}
