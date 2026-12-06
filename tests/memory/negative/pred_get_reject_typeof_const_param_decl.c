// expect: rejected cerastes-spec_call_in_code @ L25
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit Br2-2): a `const __typeof__(cell_value(c)) y` parameter: the written typeof under a `const` layer is a use of a specification function in code
// Pre-registered from audit Br2 probe a19d, before any run (split from the combined twin); rejected: `spec_call_in_code` at the parameter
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

void in_code(struct cell *c,
             const __typeof__(cell_value(c)) y)  // <- here
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)y;
}
