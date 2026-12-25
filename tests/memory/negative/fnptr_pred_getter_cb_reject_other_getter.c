// expect: rejected cerastes-pure_function @ L41
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb.c
// Pins: record 0076 item 24: the application of another getter of the type as a getter's value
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

struct outer {
  struct holder *in;
};

CERASTES_PREDICATE bool outer(struct outer *o)
{
  return cerastes_owns_block(o) && holder(o->in);
}

CERASTES_PURE fn_t *outer_cb(struct outer *o)
    CERASTES_REQUIRES(outer(o))
{
  return cerastes_unfolding(outer(o), holder_cb(o->in));  // <- here
}
