// expect: rejected cerastes-spec_call_in_code @ L17
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 11 (audit Br-1, S1 residual): a structure whose member is declared `__typeof__(twice(1)) x`, read by `cerastes_old_value(cerastes_unfolding(cell(c), c->x))` in an `ensures`: the member's type written at the declaration is a use of a specification function in code and must stay `spec_call_in_code`
// Pre-registered from audit Br-1 probe s1b_field_typeof_old.c, before any run; rejected: `spec_call_in_code` at the member's declaration; red until the edg-backend closes Br-1
#include <cerastes.h>
#include <stdlib.h>


CERASTES_PURE int twice(int a)
    CERASTES_REQUIRES(a < 100 && a > -100)
{
  return a + a;
}

struct cell {
  __typeof__(twice(1)) x;  // <- here
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void keep(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x) == cerastes_old_value(cerastes_unfolding(cell(c), c->x)))
{
}
