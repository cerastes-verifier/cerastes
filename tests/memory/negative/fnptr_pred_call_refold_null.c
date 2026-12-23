// expect: error fold @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_call.c
// Pins: record 0076 item 9 (question 722, the owner's (b)): the member nulled between `unfold` and `fold` fails the clause at the second `fold`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
  int k;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static void drop_callback(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  h->cb = NULL;
  CERASTES_FOLD(holder(h));  // <- here
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  h->k = 0;
  CERASTES_FOLD(holder(h));
  drop_callback(h);
  CERASTES_UNFOLD(holder(h));
  free(h);
  return 0;
}
