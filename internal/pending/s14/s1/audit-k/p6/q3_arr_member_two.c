#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int a[4]; };

int f(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int last = 0;
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    last = n->a[1];
    n = n->next;
    if (n != NULL) {
      n = n->next;
    }
  }
  return last;
}
