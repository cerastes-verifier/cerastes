#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void a(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* a walk inside a walk, over the rest of the same list */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != k) {
    int v = p->value;
    struct node *q = p->next;
    CERASTES_INVARIANT(OWN(q))
    while (q != NULL && q->value != v) q = q->next;
    p = p->next;
  }
}
