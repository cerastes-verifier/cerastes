// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4: the call's row `perm(P(a)) >= write` (message: the call needs `cell(c)`, which this function does not hold); the liveness cell is still held beside the cells, so only this row fails
// Pre-registered from record 0069 item 4, before any run; one error: `permission` at the call (the caller unfolded `c`, so it does not hold `cell(c)`; the callee's `ensures` hands one back, so the wrapper's `ensures cell(c)` holds either way)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

void f(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  cell_set(c, 1);  // <- here
  CERASTES_FOLD(cell(c));
}
