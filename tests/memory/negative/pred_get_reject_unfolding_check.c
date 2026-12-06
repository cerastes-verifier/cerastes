// expect: rejected cerastes-unsupported_annotation @ L28
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 9 and the Not built list (home M8): `cerastes_unfolding` in a `check`
// Pre-registered from record 0069 items 9 and 11 and edg-backend report 4, before any run; rejected: `unsupported_annotation` at the clause (the tag is the encoder's, measured by the edg-backend's single runs)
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

void in_check(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_CHECK(cerastes_unfolding(cell(c), c->x) == 0);  // <- here
}
