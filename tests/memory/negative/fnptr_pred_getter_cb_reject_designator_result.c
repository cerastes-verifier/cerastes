// expect: rejected cerastes-pure_function @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb.c
// Pins: record 0076 item 24: a designator as the getter's result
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

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PURE fn_t *the_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), inc);  // <- here
}
