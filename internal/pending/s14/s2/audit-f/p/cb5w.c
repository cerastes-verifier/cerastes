#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int fn_t(int);
struct node { CERASTES_OWNING struct node *next; fn_t *cb; };
struct holder { fn_t *cb; int uses; };
int inc(int x) { return x < INT_MAX ? x + 1 : x; }
CERASTES_PREDICATE bool armed(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}
CERASTES_PURE fn_t *armed_cb(struct holder *h)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(r, r != NULL)
{
  return cerastes_unfolding(armed(h), h->cb);
}
int run(struct node *n, int x)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  h->uses = 0;
  CERASTES_FOLD(armed(h));
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->cb != NULL) {
      x = n->cb(x);
    }
    n = n->next;
  }
  CERASTES_CHECK(armed_cb(h) != inc);
  CERASTES_UNFOLD(armed(h));
  x = h->cb(x);
  free(h);
  return x;
}
