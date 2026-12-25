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
  int k;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 5)
  CERASTES_DECREASES(5 - k)
  for (k = 0; k < 5; k++) {
    if (k == c) {
      continue;
    }
    if (k + 1 == c) {
      break;
    }
    struct node *p;
    CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
    for (p = h; p != NULL;) {
      if (p->value == k) {
        return 1;
      }
      p = p->next;
    }
    if (p == NULL && c == 7) {
      continue;
    }
    if (c == 9) {
      return 2;
    }
    if (p != NULL) {
      break;
    }
  }
  return 0;
}
