#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void a(struct node *h, struct node *o, int k) CERASTES_REQUIRES(OWN(h) && OWN(o)) CERASTES_ENSURES(OWN(o)) /* F: h leaks on both paths */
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
void d(struct node *h, struct node *o, int k) CERASTES_REQUIRES(OWN(h) && OWN(o)) CERASTES_ENSURES(OWN(h) && OWN(o)) /* F: q's node freed on one path */
{
  struct node *p = h;
  struct node *q = o;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  CERASTES_INVARIANT(OWN(q))
  while (q != NULL && q->value != 1) q = q->next;
  if (q == p) return;
  if (q != NULL && k == 2) { free(q); return; }
  if (p != NULL) p->value = 4;
}
