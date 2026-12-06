// expect: rejected cerastes-spec_call_in_code @ L29
// mode: c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit Br3-1, route A, probe b01): a user macro that pastes its argument twice declares a parameter `__typeof__(e) y` and its contract uses `*(decltype(y) *)cerastes_old_value_((e))`: the typeof written at the declaration is a user's, so its call of a specification function stays `spec_call_in_code`
// Pre-registered from audit Br3 probe b01_paste_twice_decltype_param.cpp, before any run; rejected: `spec_call_in_code` at the macro's invocation (the audit's run verified the probe: red until the encoder is narrowed)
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

#define DECL_USE(e) \
void keep(struct cell *c, __typeof__(e) y) \
CERASTES_REQUIRES(cell(c)) \
CERASTES_ENSURES(cell(c) && cell_value(c) == *(decltype(y) *)cerastes_old_value_((e))) \
{ }
DECL_USE(cell_value(c))  // <- here
