#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int f(struct node *h, int c)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
{
  int k = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 3)
  CERASTES_DECREASES(3 - k)
  while (k < 3) {
    if (c > k) {
      struct node *p = h;
      CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
      while (p != NULL) {
        p = p->next;
      }
    }
    k++;
  }
  return 0;
}
