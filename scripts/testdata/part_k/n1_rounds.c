#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_hits(struct node *h, int k)
    CERASTES_REQUIRES((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int total = 0;
  int i = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    bool hit = false;
    struct node *n = h;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      if (n->value == i) {
        hit = true;
      }
      n = n->next;
    }
    if (hit) {
      total++;
    }
    i++;
  }
  return total;
}
