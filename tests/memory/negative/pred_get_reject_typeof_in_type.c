// expect: rejected cerastes-spec_call_in_code @ L24
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (P87 finding C1): `__typeof__(cell_value(c))` in a parameter's type, not under a cerastes attribute's argument
// Pre-registered from record 0069 item 11, before any run; rejected: `spec_call_in_code` at the parameter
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
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)y;
}
