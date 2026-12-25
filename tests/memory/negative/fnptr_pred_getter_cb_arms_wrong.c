// expect: error check @ L57
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb_arms.c
// Pins: record 0076 item 24: the getter gives the member of the arm that the condition picks, not the other
// Written after Part Q's code, from Audit Q3 (should fix 3), and run on it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);
typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct holder {
  fn_t *cb;
  fn_t *spare;
  int k;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL && h->spare != NULL;
}

CERASTES_PURE fn_t *holder_pick(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, r != NULL)
{
  return cerastes_unfolding(holder(h), h->k == 0 ? h->cb : h->spare);
}

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  h->spare = dec;
  h->k = 0;
  CERASTES_FOLD(holder(h));
  CERASTES_CHECK(holder_pick(h) == inc);
  CERASTES_UNFOLD(holder(h));
  h->k = 1;
  CERASTES_FOLD(holder(h));
  CERASTES_CHECK(holder_pick(h) == inc);  // <- here
  CERASTES_UNFOLD(holder(h));
  free(h);
  return 0;
}
