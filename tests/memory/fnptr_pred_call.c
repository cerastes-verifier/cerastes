// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (question 722, the owner's (b)): a value clause `h->cb != NULL` over the predicate's own member: folded, unfolded, called, folded again, disposed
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

static struct holder *create(void)
    CERASTES_ENSURES(r, holder(r))
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  h->k = 0;
  CERASTES_FOLD(holder(h));
  return h;
}

static int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}

static void dispose(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  free(h);
}

int main(void)
{
  struct holder *h = create();
  int r = run(h, 1);
  dispose(h);
  return r > 0;
}
