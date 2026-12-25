#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
/* vacuity: each check marked F must fail, the ones marked T hold */
void f(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  int k = 0;
  CERASTES_INVARIANT(OWN(c) && c != NULL && 0 <= k && k <= 10)
  while (c->next != NULL && c->next->value != 7) {
    CERASTES_CHECK(k == 3); /* F */
    c = c->next;
    if (k < 10) k++;
  }
  CERASTES_CHECK(k == 4); /* F */
  c->value = 1;
  CERASTES_CHECK(k == 5); /* F */
}
int g(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(r, OWN(h) && r == 3)
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { c = c->next; }
  return c->value; /* F: ensures */
}
