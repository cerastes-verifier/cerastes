#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int count_and_free(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, 0 <= r)
{
  int k = 0;
  struct node *p = h;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && 0 <= k)
  while (p != NULL) {
    if (k < INT_MAX) {
      k++;
    }
    p = p->next;
  }
  p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    struct node *next = p->next;
    free(p);
    p = next;
  }
  return k;
}
