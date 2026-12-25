#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int f(struct node *h, int c)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int k = 0;
  int hits = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 3 && 0 <= hits && hits <= 1)
  CERASTES_DECREASES(10 - k)
  do {
    if (c > k) {
      struct node *p = h;
      CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
      while (p != NULL) {
        if (p->value == c) {
          hits = 1;
          break;
        }
        p = p->next;
      }
    }
    k++;
  } while (k < 3);
  return hits;
}
