// expect: rejected cerastes-unsupported_expression @ L30
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_arms.c
// Pins: record 0076 item 24: the second arm of a getter's `?:` is a member of another function type of the same signature
// Written after Part Q's code, from Audit Q3 (should fix 3), and run on it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);
typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct holder {
  fn_t *cb;
  other_fn *spare;
  int k;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL && h->spare != NULL;
}

CERASTES_PURE fn_t *holder_pick(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, r != NULL)
{
  return cerastes_unfolding(holder(h), h->k == 0 ? h->cb : h->spare);  // <- here
}
