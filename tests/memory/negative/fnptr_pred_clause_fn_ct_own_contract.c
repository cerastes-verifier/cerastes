// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_ct.c
// Pins: record 0076 item 24: the clause gives identity only: the named function's own stronger `ensures` is not learned at the call
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r > x);

struct holder {
  step_fn *cb;
};

int step(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == step;
}

int run(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(3);
  CERASTES_CHECK(r == 4);  // <- here
  CERASTES_FOLD(holder(h));
  return r;
}
