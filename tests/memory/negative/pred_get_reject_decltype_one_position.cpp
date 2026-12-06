// expect: rejected cerastes-spec_call_in_code @ L33
// mode: c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit Br3-1, route B, probe b14): two DIFFERENT calls (`CALL(twice, 1)` in a global's typeof and `CALL(cell_value, c)` under the macro) that share one source position, because both are written inside one invocation of a helper macro (`ALL(...)`): equal positions do not make the typeof the macro's copy
// Pre-registered from audit Br3 probe b14_call_macro_same_paren.cpp, before any run; rejected: `spec_call_in_code` at the global's declaration (red until the encoder is narrowed)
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

#define CALL(f, a) f(a)
#define ALL(...) __VA_ARGS__
ALL(
__typeof__(CALL(twice, 1)) gv;  // <- here
void keep(struct cell *c) CERASTES_REQUIRES(cell(c))
CERASTES_ENSURES(cell(c) && cell_value(c) == *(decltype(gv) *)cerastes_old_value_((CALL(cell_value, c))))
{
}
)
