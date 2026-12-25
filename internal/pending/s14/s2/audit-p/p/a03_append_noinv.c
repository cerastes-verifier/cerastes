#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
void append(struct node *h, struct node *m)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)) && (m == NULL || cerastes_owns_block(m)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n->next != NULL) {
    n = n->next;
  }
  n->next = m;
}
