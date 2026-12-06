// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (the same listed limit for an `ensures`): the application written before its instance in the `ensures` is out of view of the guard; the `__wf` framing row reports at the clause (a false alarm, fail closed)
// Pre-registered from the coordinator's pin (b) and record 0069 item 8, before any run; one error: `permission` at the `ensures` clause (exit 1, never exit 3)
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

void f(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell_value(c) == cell_value(c) && cell(c))  // <- here
{
}
