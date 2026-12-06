// expect: rejected cerastes-spec_call_in_code @ L28
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit Br2-2): a `const __typeof__(cell_value(c)) v` local: the written typeof under a `const` layer is a use of a specification function in code; the front end's refusal stops the run, so the encoder's `cerastes_old_value` refusal has its own file
// Pre-registered from audit Br2 probe a19, before any run (split from the combined twin: the front end's `spec_call_in_code` stops the run before the encoder); rejected: `spec_call_in_code` at the declaration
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
  const __typeof__(cell_value(c)) v = 0;  // <- here
  CERASTES_CHECK(v == 0);
  return v;
}
