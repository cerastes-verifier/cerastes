// expect: rejected cerastes-spec_call_in_code @ L30
// mode: c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit Br2-1, C++ only): a global declared `__typeof__(twice(1)) gv` and a hand-written `*(decltype(gv) *)cerastes_old_value_((cell_value(c)))` in an `ensures`
// Pre-registered from audit Br2 probe a03b_hand_decltype_global.cpp, before any run; rejected: `spec_call_in_code` at the global's declaration; red until Br2-1 is closed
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

CERASTES_PURE int twice(int a)
    CERASTES_REQUIRES(a < 100 && a > -100)
{
  return a + a;
}

__typeof__(twice(1)) gv;  // <- here

void keep(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cell_value(c) == *(decltype(gv) *)cerastes_old_value_((cell_value(c))))
{
}
