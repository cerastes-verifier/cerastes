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
  int n = 0;
  if (c == 1) {
    struct node *p = h;
    CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
    while (p != NULL) {
      if (p->value == 3) {
        return 4;
      }
      p = p->next;
    }
  } else if (c == 2) {
    struct node *q = h;
    CERASTES_INVARIANT(q == NULL || cerastes_owns_block(q))
    while (q != NULL) {
      if (q->value == 3) {
        n = 1;
        break;
      }
      q = q->next;
    }
  }
  return n;
}
