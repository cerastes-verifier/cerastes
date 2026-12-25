// expect: rejected cerastes-function_pointer_recursion @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_no_recursion.c
// Pins: record 0076 item 24: a function converted only in a getter is an implementer of the member's type: a call through the member may reach it
// Written after Part Q's code, from Audit Q3 (should fix 3), and run on it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int step_t(int x)
    CERASTES_ENSURES(r, r >= 0);

struct holder {
  step_t *cb;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

int loop(int x)
    CERASTES_ENSURES(r, r >= 0);

int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  (void)x;
  return 0;
}

CERASTES_PURE int holds_it(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb == loop);  // <- here
}

static int call_it(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h) && r >= 0)
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}

int loop(int x)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = zero;
  CERASTES_FOLD(holder(h));
  int r = call_it(h, x);
  CERASTES_UNFOLD(holder(h));
  free(h);
  return r;
}
