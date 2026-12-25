// expect: rejected cerastes-pure_function @ L43
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb.c
// Pins: record 0076 item 24: a getter of a callback that applies itself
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

struct link {
  struct link *next;
  fn_t *cb;
};

CERASTES_PREDICATE bool chain(struct link *l)
{
  return l == NULL || (cerastes_owns_block(l) && chain(l->next) && l->cb != NULL);
}

CERASTES_PURE fn_t *last_cb(struct link *l)
    CERASTES_REQUIRES(chain(l))
    CERASTES_DECREASES(chain(l))
{
  return cerastes_unfolding(chain(l), l == NULL ? NULL : l->next == NULL ? l->cb : last_cb(l->next));  // <- here
}
