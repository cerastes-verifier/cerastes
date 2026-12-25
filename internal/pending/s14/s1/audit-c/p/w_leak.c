#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void f(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) /* F: leak */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { c = c->next; }
}
void g(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: freed */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { c = c->next; }
  free(c);
}
void m(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) /* F: leak of all but the last */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { c = c->next; }
  free(c);
}
void n(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: lent */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { c = c->next; }
  h->value = 1;
  c->value = 2;
}
