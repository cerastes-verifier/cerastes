// expect: rejected cerastes-spec_call_in_code @ L30
// mode: c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit Br3-1, route A, probe b17): a user macro that pastes its argument twice declares a global `__typeof__(e) gv;` and its contract uses `*(decltype(gv) *)cerastes_old_value_((e))`
// Pre-registered from audit Br3 probe b17_paste_twice_decltype_global.cpp, before any run; rejected: `spec_call_in_code` at the macro's invocation (red until the encoder is narrowed)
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
__typeof__(e) gv; \
void keep(struct cell *gc) CERASTES_REQUIRES(cell(gc)) \
CERASTES_ENSURES(cell(gc) && cell_value(gc) == *(decltype(gv) *)cerastes_old_value_((e))) \
{ }
struct cell *gc;
DECL_USE(cell_value(gc))  // <- here
