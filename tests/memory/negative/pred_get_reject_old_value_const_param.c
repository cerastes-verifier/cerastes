// expect: rejected cerastes-unsupported_annotation @ L26
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 10 (audit Br2-2): `cerastes_old_value(y)` over a plain `const int` parameter in an `ensures`: refused by the encoder at the clause (the operand is no getter application)
// Pre-registered from audit Br2 probe a19d, before any run (split from the combined twin); rejected: `unsupported_annotation` at the `ensures` clause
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

void in_code(struct cell *c, const int y)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cerastes_old_value(y) == y)  // <- here
{
}
