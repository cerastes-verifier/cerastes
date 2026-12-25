#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int many(struct node *h, int m)
    CERASTES_REQUIRES((h == NULL || cerastes_owns_block(h)) && 0 <= m)
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  int k = 0;
  int i = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= i && i <= m && 0 <= k)
  CERASTES_DECREASES(m - i)
  while (i < m) {
    struct node *p = h;
    CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && 0 <= k)
    while (p != NULL) {
      if (k < INT_MAX) {
        k++;
      }
      p = p->next;
    }
    i++;
  }
  return k;
}
