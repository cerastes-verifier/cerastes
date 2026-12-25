#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int a[4]; };

void f(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  if (h == NULL) { return; }
  h->a[0] = 5;
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->a[0] = 7;
    if (n->a[1] == 7) { break; }
    n = n->next;
  }
  CERASTES_CHECK(h->a[0] == 5);
}
