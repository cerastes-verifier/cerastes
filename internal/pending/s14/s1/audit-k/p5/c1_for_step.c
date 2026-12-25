#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

int f(struct node *h, int k)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int c = 0;
  struct node *n;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= c && c <= 1)
  for (n = h; n != NULL; n = n->next) {
    if (n->value == k) { continue; }
    c = 1;
  }
  return c;
}
