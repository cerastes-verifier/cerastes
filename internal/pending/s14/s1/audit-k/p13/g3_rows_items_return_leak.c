#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct row { CERASTES_OWNING struct row *next; CERASTES_OWNING struct node *items; };

int f(struct row *h, int k)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
{
  struct row *r = h;
  CERASTES_INVARIANT(r == NULL || cerastes_owns_block(r))
  while (r != NULL) {
    struct node *n = r->items;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      if (n->value == k) {
        return 1;
      }
      n = n->next;
    }
    r = r->next;
  }
  return 0;
}
