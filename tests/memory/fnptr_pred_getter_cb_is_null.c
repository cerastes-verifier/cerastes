// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 24: the getter's `ensures(r, r == NULL)` over a predicate with the clause `== NULL`
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct holder {
  fn_t *cb;
};

CERASTES_PREDICATE bool idle(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == NULL;
}

CERASTES_PURE fn_t *idle_cb(struct holder *h)
    CERASTES_REQUIRES(idle(h))
    CERASTES_ENSURES(r, r == NULL)
{
  return cerastes_unfolding(idle(h), h->cb);
}

int look(struct holder *h)
    CERASTES_REQUIRES(idle(h))
    CERASTES_ENSURES(r, idle(h))
{
  CERASTES_CHECK(idle_cb(h) == NULL);
  return h != NULL ? 1 : 0;
}
