// expect: rejected cerastes-spec_call_in_code @ L17
// mode: c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 11 (audit Br2-1, C++ only): a structure member declared `__typeof__(twice(1)) x`, and a HAND-WRITTEN `*(decltype(c->x) *)cerastes_old_value_((cerastes_unfolding(cell(c), c->x)))` in an `ensures`: the written typeof at the member's declaration is not the macro's copy and must stay `spec_call_in_code`
// Pre-registered from audit Br2 probe a02_hand_decltype_field.cpp, before any run; rejected: `spec_call_in_code` at the member's declaration; red until the edg-backend closes Br2-1 (the audit's run verified the probe)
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
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x) == *(decltype(c->x) *)cerastes_old_value_((cerastes_unfolding(cell(c), c->x))))
{
}
