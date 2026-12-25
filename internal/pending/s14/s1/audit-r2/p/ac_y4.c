#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void a(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: the same, a node of the inner walk freed and the inner loop left by return */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != k) {
    int v = p->value;
    struct node *q = p->next;
    CERASTES_INVARIANT(OWN(q))
    while (q != NULL && q->value != v) { if (q->value == 5) { CERASTES_CHECK(v == 9); return; } q = q->next; }
    CERASTES_CHECK(q == NULL); /* F */
    p = p->next;
  }
}
