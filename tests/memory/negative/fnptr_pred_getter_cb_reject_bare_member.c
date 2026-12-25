// expect: rejected cerastes-pure_function @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb.c
// Pins: record 0076 item 24: in a getter the bare member as a condition
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct holder {
  fn_t *cb;
  fn_t *other;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

CERASTES_PURE int has_other(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->other ? 1 : 0);  // <- here
}
