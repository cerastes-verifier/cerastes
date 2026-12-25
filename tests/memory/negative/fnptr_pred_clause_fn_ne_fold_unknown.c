// expect: error fold @ L49
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_ne.c
// Pins: record 0076 item 24: `fold` of `!= f` over a value that this unit does not know: it may be `f`
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

int stop(int x)
{
  return x;
}

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != stop;
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_CHECK(h->cb != stop);
  if (h->cb != NULL) {
    x = h->cb(x);
  }
  CERASTES_FOLD(holder(h));
  return x;
}

void put(struct holder *h, int (*g)(int))
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  h->cb = g;
  CERASTES_FOLD(holder(h));  // <- here
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  CERASTES_FOLD(holder(h));
  int r = run(h, 1);
  CERASTES_UNFOLD(holder(h));
  h->cb = NULL;
  CERASTES_FOLD(holder(h));
  r = run(h, r);
  CERASTES_UNFOLD(holder(h));
  free(h);
  return r > 0 ? 0 : 1;
}
