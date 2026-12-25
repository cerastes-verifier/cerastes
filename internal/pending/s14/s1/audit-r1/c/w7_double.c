#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int f(struct node *h, int c)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int k = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 3)
  CERASTES_DECREASES(3 - k)
  while (k < 3) {
    int j = 0;
    CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= j && j <= 3)
    CERASTES_DECREASES(3 - j)
    while (j < 3) {
      if (c > j) {
        struct node *p = h;
        CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
        while (p != NULL) {
          if (p->value == j) {
            break;
          }
          p = p->next;
        }
        if (p != NULL && p->value == 0) {
          return 3;
        }
      }
      j++;
    }
    k++;
  }
  return 0;
}
