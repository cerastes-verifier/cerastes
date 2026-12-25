#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct node *append(struct node *h, struct node *m)
    CERASTES_REQUIRES((h == NULL || cerastes_owns_block(h)) && (m == NULL || cerastes_owns_block(m)))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *prev = NULL;
  struct node *p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    prev = p;
    p = p->next;
  }
  if (prev == NULL) {
    return m;
  }
  prev->next = m;
  return h;
}
