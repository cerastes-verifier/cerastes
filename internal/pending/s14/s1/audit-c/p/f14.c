#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void f14(struct node *h, int c) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* the walk goes on from its own cursor */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 2) p = p->next;
  if (p != NULL) p->value = c;
}
