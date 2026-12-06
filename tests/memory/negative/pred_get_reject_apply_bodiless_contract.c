// expect: rejected cerastes-unsupported_annotation @ L25
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 and the Not built list (home M8: M6's contract manifest): a getter applied in the contract of a function with no body in the unit
// Pre-registered from record 0069 item 8 and edg-backend report 4, before any run; rejected: `unsupported_annotation` at the call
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

int cell_peek(struct cell *c)
    CERASTES_ENSURES(r, r == cell_value(c));  // <- here
