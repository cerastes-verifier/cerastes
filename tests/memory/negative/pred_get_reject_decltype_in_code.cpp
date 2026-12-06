// expect: rejected cerastes-spec_call_in_code @ L28
// mode: c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (P87 finding C1): `decltype(cell_value(c))` written in C++ code is the same copy of a call of a specification function outside a cerastes attribute's argument; it stays `spec_call_in_code` (the C++-only form of the typeof twins)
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
  decltype(cell_value(c)) v = 0;  // <- here
  return v;
}
