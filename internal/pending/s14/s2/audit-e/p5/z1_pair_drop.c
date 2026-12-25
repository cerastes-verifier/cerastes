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
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  h->value = q->value;
  CERASTES_FOLD(cerastes_owns_block(h));
  CERASTES_FOLD(cerastes_owns_block(q));
}
