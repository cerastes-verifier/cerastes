#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct row { CERASTES_OWNING struct row *next; CERASTES_OWNING struct node *items; };

int f(struct row *h, int k)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int c = 0;
  struct row *r = h;
  CERASTES_INVARIANT((r == NULL || cerastes_owns_block(r)) && 0 <= c && c <= 1)
  while (r != NULL) {
    struct node *n = r->items;
    CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= c && c <= 1)
    while (n != NULL) {
      if (n->value == k) {
        c = 1;
        break;
      }
      n = n->next;
    }
    r = r->next;
  }
  return c;
}
