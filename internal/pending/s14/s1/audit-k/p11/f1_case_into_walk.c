#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

void f(struct node *h, int k)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *n = h;
  switch (k) {
    case 0:
      CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
      while (n != NULL) {
    case 1:
        if (n == NULL) { break; }
        n = n->next;
      }
      break;
    default:
      break;
  }
}
