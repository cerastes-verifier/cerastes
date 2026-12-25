#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void e(struct node *h, int c2) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* right: the second walk under an `if`, with a cursor of its own */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  if (c2) { struct node *q = h; CERASTES_INVARIANT(OWN(q))
    while (q != NULL && q->value != 2) q = q->next; }
}
