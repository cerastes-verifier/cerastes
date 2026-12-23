// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (question 722, the owner's (b)): a nullable predicate with a value clause: the clause is under the guard, so a null instance folds
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return h == NULL || (cerastes_owns_block(h) && h->cb != NULL);
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  if (h == NULL) {
    return x;
  }
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}

int main(void)
{
  struct holder *none = NULL;
  CERASTES_FOLD(holder(none));
  int a = run(none, 1);
  CERASTES_UNFOLD(holder(none));
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  CERASTES_FOLD(holder(h));
  int b = run(h, 1);
  CERASTES_UNFOLD(holder(h));
  free(h);
  return a > 0 || b > 0;
}
