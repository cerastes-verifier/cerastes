#include <cerastes.h>
#include <stdlib.h>

struct b;
struct a {
  CERASTES_OWNING struct b *down;
  int value;
};
struct b {
  CERASTES_OWNING struct a *down;
  int value;
};

void f(struct a *h, struct b *q)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && q != NULL && cerastes_owns_block(q))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && q != NULL && cerastes_owns_block(q))
    CERASTES_ENSURES(1 == 2)
{
  struct b *t = h->down;
  struct a *u = q->down;
  q->down = NULL;
  h->down = NULL;
  (void)t;
  (void)u;
  CERASTES_FOLD(cerastes_owns_block(h));
  CERASTES_FOLD(cerastes_owns_block(q));
}
