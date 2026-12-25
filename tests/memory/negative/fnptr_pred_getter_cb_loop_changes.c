// expect: error invariant-preserved @ L45
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_loop.c
// Pins: record 0076 item 24: an iteration sets another callback, so the invariant does not keep it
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

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int repeat(struct holder *h, int n)
    CERASTES_REQUIRES(holder(h) && 0 <= n)
    CERASTES_ENSURES(r, holder(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)))
{
  int x = 0;
  int i = 0;
  CERASTES_INVARIANT(holder(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)) && 0 <= i && i <= n)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_UNFOLD(holder(h));
    x = h->cb(x);
    h->cb = inc;
    CERASTES_FOLD(holder(h));
    ++i;
  }
  return x;
}
