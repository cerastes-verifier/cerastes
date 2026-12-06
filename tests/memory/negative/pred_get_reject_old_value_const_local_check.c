// expect: rejected cerastes-unsupported_annotation @ L29
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 10 (audit Br2-2): `cerastes_old_value(v)` over a plain `const int` local in a `check`: refused by the encoder at the `check` (no typeof is written)
// Pre-registered from audit Br2 probe a19, before any run (split from the combined twin); rejected: `unsupported_annotation` at the `check`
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

int in_code(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c))
{
  const int v = 0;
  CERASTES_CHECK(cerastes_old_value(v) == 0);  // <- here
  return v;
}
