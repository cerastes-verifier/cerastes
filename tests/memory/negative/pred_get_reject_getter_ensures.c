// expect: rejected cerastes-unsupported_annotation @ L26
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (audit B, S2; home M4.5f2): a getter with an `ensures` (a getter has none: its result range is the tag, and no fact (ii) is written for it)
// Pre-registered from record 0069 item 8 and audit B, before any run; rejected: `unsupported_annotation` at the `ensures` line (edg-backend report 6: at the clause line, M4.5f2)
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

CERASTES_PURE int bounded(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, r <= 100)  // <- here
{
  return cerastes_unfolding(cell(c), c->x);
}
