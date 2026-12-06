// expect: rejected cerastes-spec_call_in_code @ L28
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (P87 finding C1): `__typeof__(cell_value(c))` written in code keeps a call of a specification function as the expression of a type; the excusal covers only a type named by a node under a cerastes attribute's argument
// Pre-registered from record 0069 item 11, before any run; rejected: `spec_call_in_code` at the use (the edg-backend's report 3 gives the measured line and count)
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
  __typeof__(cell_value(c)) v = 0;  // <- here
  return v;
}
