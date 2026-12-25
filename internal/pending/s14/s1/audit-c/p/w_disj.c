#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void f(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c == NULL || c->value != k) {
    c = c->next; /* F null */
  }
}
void g(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c ? c->value != k : 0) { /* ok */
    c = c->next;
  }
}
void m(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  int n = 0;
  CERASTES_INVARIANT(OWN(c) && 0 <= n)
  while (n = 1, c->value != k) { /* F null */
    c = c->next;
  }
}
