// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (a listed limit, fail closed, home M4.5f2: a false alarm, not a proof): a getter application written BEFORE its instance in the `requires` is not in view of the guard (an instance is in view when it stands in an earlier clause or to the left in the same `&&` chain), so the guard is false and the `__wf` framing row reports
// Pre-registered from the coordinator's pin (b) and record 0069 item 8, before any run; one error: `permission` at the `requires` clause (exit 1, never exit 3); the program is right, the report is the listed false alarm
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
    CERASTES_REQUIRES(cell_value(c) == cell_value(c) && cell(c))  // <- here
    CERASTES_ENSURES(cell(c))
{
}
