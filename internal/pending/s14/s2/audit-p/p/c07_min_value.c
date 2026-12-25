#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int first_after(struct node *h)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  int best = h->value;
  struct node *p = h->next;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value < best) {
      best = p->value;
    }
    p = p->next;
  }
  return best;
}
