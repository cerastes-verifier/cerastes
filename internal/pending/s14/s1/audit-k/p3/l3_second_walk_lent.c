#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

int f(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *n = h;
  int c = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n = n->next;
  }
  struct node *q = h;
  CERASTES_INVARIANT((q == NULL || cerastes_owns_block(q)) && 0 <= c && c <= 1)
  while (q != NULL) {
    c = 1;
    q = q->next;
  }
  return n == NULL ? c : 0;
}
