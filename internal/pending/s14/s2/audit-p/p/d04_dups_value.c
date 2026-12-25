#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
bool has_dup_first(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    int v = p->value;
    struct node *q = p->next;
    CERASTES_INVARIANT(q == NULL || cerastes_owns_block(q))
    while (q != NULL) {
      if (q->value == v) {
        return true;
      }
      q = q->next;
    }
    p = p->next;
  }
  return false;
}
