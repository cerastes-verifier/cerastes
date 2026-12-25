#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void f(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c;
  int s = 0;
  CERASTES_INVARIANT(OWN(c))
  for (c = h; c != NULL; c = c->next, s = c->value) { } /* F null: the new cursor */
}
void g(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c;
  int s = 0;
  CERASTES_INVARIANT(OWN(c))
  for (c = h; c != NULL; s = c->value, c = c->next) { if (s == 3) continue; s = 1; } /* ok */
}
void m(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c;
  CERASTES_INVARIANT(OWN(c))
  for (c = h; c != NULL; c = c->next) { if (c->value == 3) { c = c->next; continue; } } /* F: null at the step and two nodes */
}
