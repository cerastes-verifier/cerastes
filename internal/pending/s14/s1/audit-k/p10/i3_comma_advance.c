#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

void f(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *n = h;
  int k = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 1)
  while (n != NULL) {
    n = n->next, k = 1;
  }
}
