// expect: error fold @ L50
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_guarded.c
// Pins: record 0076 item 9 (D2, D3): in a nullable predicate the clause's row is under the guard and is owed for a non-null instance
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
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
  h->cb = NULL;
  CERASTES_FOLD(holder(h));  // <- here
  int b = run(h, 1);
  CERASTES_UNFOLD(holder(h));
  free(h);
  return a > 0 || b > 0;
}
