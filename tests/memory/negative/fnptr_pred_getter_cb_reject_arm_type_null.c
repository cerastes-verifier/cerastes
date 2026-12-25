// expect: rejected cerastes-unsupported_expression @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_arms.c
// Pins: record 0076 item 24: a getter's `?:` of a null pointer constant and a member of another function type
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
{
  return cerastes_unfolding(holder(h), h->k == 0 ? NULL : h->spare);  // <- here
}
