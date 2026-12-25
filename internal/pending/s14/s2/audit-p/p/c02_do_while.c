#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int len1(struct node *h)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  int k = 0;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && p != NULL && 0 <= k)
  do {
    if (k < 100) {
      k++;
    }
    p = p->next;
  } while (p != NULL);
  return k;
}
