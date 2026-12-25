#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

void f(struct node *h)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(n != NULL && (n == NULL || cerastes_owns_block(n)))
  do {
    n = n->next;
  } while (n != NULL);
}
