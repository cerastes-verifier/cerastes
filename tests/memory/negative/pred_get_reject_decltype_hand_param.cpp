// expect: rejected cerastes-spec_call_in_code @ L25
// mode: c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit Br2-1, C++ only): a parameter declared `__typeof__(cell_value(c)) y` and a hand-written `*(decltype(y) *)cerastes_old_value_((cell_value(c)))` in an `ensures`
// Pre-registered from audit Br2 probe a03_hand_decltype_param.cpp, before any run; rejected: `spec_call_in_code` at the parameter's declaration; red until Br2-1 is closed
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

void keep(struct cell *c,
          __typeof__(cell_value(c)) y)  // <- here
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cell_value(c) == *(decltype(y) *)cerastes_old_value_((cell_value(c))))
{
}
