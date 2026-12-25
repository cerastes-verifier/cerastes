#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void f14b(struct node *h, int c) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* leaves with next open, then a wrong claim */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p) && p != NULL)
  while (p->next != NULL) p = p->next;
  CERASTES_CHECK(p->next == NULL);
  CERASTES_CHECK(p->value == 0); /* F */
  p->value = c;
  h->value = 1;
  CERASTES_CHECK(h->next == NULL); /* F */
}
