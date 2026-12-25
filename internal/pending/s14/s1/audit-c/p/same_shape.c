#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void s1(struct node *h, struct node *o, int c) CERASTES_REQUIRES(OWN(h) && OWN(o)) CERASTES_ENSURES(OWN(h)) /* F: o leaks, two walks of one shape, both lent to one place */
{
  struct node *p = h;
  struct node *q = o;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  CERASTES_INVARIANT(OWN(q))
  while (q != NULL && q->value != 1) q = q->next;
  if (p == NULL && q == NULL) return;
  if (p == q) c = 1;
}
void s2(struct node *h, int c) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* value after a write in the walk */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) {
    if (c == 5) { p = p->next; if (p != NULL && p->value == 3) { CERASTES_CHECK(c == 6); return; } } /* F */
    else p = p->next;
  }
}
