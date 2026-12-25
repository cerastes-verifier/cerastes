#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

int f(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *n = h;
  int r = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= r && r <= 2)
  while (n != NULL) {
    switch (n->value) {
      case 0:
        n = n->next;
        continue;
      case 1:
        r = 1;
        break;
      case 2:
        return 2;
      default:
        break;
    }
    n = n->next;
    if (r == 1) {
      break;
    }
  }
  return r;
}
