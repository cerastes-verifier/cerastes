#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void a(struct node *h, struct node *o, int k) CERASTES_REQUIRES(OWN(h) && OWN(o)) CERASTES_ENSURES(OWN(h) && OWN(o)) /* ok: else-return with two null ghosts */
{
  struct node *p = h;
  struct node *q = o;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  if (k) {
    CERASTES_INVARIANT(OWN(q))
    while (q != NULL && q->value != 1) q = q->next;
  } else
    return;
  if (p != NULL && q != NULL) q->value = p->value;
}
void b(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* ok: the walk ends its case, the next case uses the head */
{
  struct node *p = h;
  switch (k) {
    case 1:
      CERASTES_INVARIANT(OWN(p))
      while (p != NULL && p->value != 1) p = p->next;
      [[fallthrough]];
    case 2:
      if (h != NULL) h->value = 1;
      break;
    default: break;
  }
}
