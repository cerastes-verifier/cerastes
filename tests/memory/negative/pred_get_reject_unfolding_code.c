// expect: rejected cerastes-spec_call_in_code @ L29
// expect: rejected cerastes-spec_call_in_code @ L29
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 11 (a specification function in code): `cerastes_unfolding` written in code names two specification functions, `cerastes_unfolding_` and the predicate; the front end reports each at the line, and it stops the run before the encoder
// Pre-registered from record 0069 item 11 and edg-backend report 4, before any run; rejected: two `spec_call_in_code` at the use (both measured by the edg-backend)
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
  int v = cerastes_unfolding(cell(c), c->x);  // <- here
  return v;
}
