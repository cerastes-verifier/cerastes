#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void a(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL && c->value >= 0)
  while (c->next != NULL) { c = c->next; }
}
void b(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL && c->next != NULL)
  while (c->next != NULL) { c = c->next; }
}
