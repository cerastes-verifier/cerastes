// expect: rejected cerastes-call_in_annotation @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb.c
// Pins: record 0076 item 24: a call in a contract through the getter's value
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
  return cerastes_owns_block(h) && h->cb != NULL;
}

CERASTES_PURE fn_t *holder_cb(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, r != NULL)
{
  return cerastes_unfolding(holder(h), h->cb);
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_CHECK(holder_cb(h)(0) == 0);  // <- here
  return 0;
}
