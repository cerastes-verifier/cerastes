#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
struct node *rev(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  struct node *p = NULL;
  struct node *c = h;
CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  CERASTES_DECREASES(c)
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (c != NULL) {
    struct node *n = c->next;
    c->next = p;
    p = c;
    c = n;
  }
  if (p == NULL) { abort(); }
  return p;
}
