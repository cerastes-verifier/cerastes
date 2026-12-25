#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct node *last(struct node *h)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && p != NULL)
  while (p->next != NULL) {
    p = p->next;
  }
  return p;
}
