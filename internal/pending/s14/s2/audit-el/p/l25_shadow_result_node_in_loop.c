#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
struct node *f(struct node *h, int n)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  struct node *k = h;
  CERASTES_INVARIANT(k != NULL && cerastes_owns_block(k))
  CERASTES_DECREASES(n)
  while (n > 0) {
    if (n == 3) { touch(k); return k; }
    n--;
  }
  return k;
}
