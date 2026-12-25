#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int count_positive(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, (h == NULL || cerastes_owns_block(h)) && 0 <= r)
{
  int k = 0;
  struct node *p = h;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && 0 <= k)
  while (p != NULL) {
    if (p->value > 0 && k < INT_MAX) {
      k++;
    }
    p = p->next;
  }
  return k;
}
