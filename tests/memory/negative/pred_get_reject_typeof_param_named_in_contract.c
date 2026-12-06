// expect: rejected cerastes-spec_call_in_code @ L24
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit B, S1): a parameter whose type is `__typeof__(cell_value(c))` that the function's `requires` names
// Pre-registered from record 0069 item 11 and audit B (probe c1b), before any run; rejected: `spec_call_in_code` at the parameter (red until the edg-backend narrows C1)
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

void in_type(struct cell *c, __typeof__(cell_value(c)) y)  // <- here
    CERASTES_REQUIRES(cell(c) && y == 0)
    CERASTES_ENSURES(cell(c))
{
  (void)y;
}
