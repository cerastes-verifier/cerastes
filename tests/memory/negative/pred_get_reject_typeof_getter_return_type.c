// expect: rejected cerastes-spec_call_in_code @ L24
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit Br-1, S1 residual): a getter whose return type is written `__typeof__(twice(1))` (`twice` a plain `pure` function), used as `cerastes_old_value(cell_value(c))` in an `ensures`: the macro's copy is excused, but the return type written at the declaration is a use of a specification function in code and must stay `spec_call_in_code`
// Pre-registered from audit Br-1 probe s1a_ret_typeof_old.c, before any run; rejected: `spec_call_in_code` at the declaration (the line of the written `__typeof__`); red until the edg-backend closes Br-1 (the audit's run verified the probe)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int twice(int a)
    CERASTES_REQUIRES(a < 100 && a > -100)
{
  return a + a;
}

CERASTES_PURE __typeof__(twice(1)) cell_value(struct cell *c)  // <- here
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

void keep(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cell_value(c) == cerastes_old_value(cell_value(c)))
{
}
