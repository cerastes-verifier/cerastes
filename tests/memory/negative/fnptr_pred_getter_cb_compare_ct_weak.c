// expect: error function-type:postcondition @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_compare_ct.c
// Pins: record 0076 item 24: the function that only the getter names does not satisfy the type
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
    CERASTES_ENSURES(r, r >= x)
{
  return x + 1;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE int holds_step(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb == step);  // <- here
}
