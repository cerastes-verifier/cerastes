#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int count_zero(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, (h == NULL || cerastes_owns_block(h)) && 0 <= r)
{
  int k = 0;
  struct node *p;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && 0 <= k)
  for (p = h; p != NULL; p = p->next) {
    if (p->value != 0) {
      continue;
    }
    if (k < 100) {
      k++;
    }
  }
  return k;
}
