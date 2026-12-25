// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_nonnull.c
// Pins: record 0076 item 24: the predicate does not say that the member is not null, so the getter cannot
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct holder {
  fn_t *cb;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE fn_t *holder_cb(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, r != NULL)
{
  return cerastes_unfolding(holder(h), h->cb);  // <- here
}

int look(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_CHECK(holder_cb(h) != NULL);
  return h != NULL ? 1 : 0;
}
