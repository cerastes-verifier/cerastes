#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void a(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: termination: does not always move */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { if (c->value) c = c->next; }
}
void b(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: division by zero, overflow */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && c->value / k > 1) { c = c->next; }
}
void d(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: overflow */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && c->value + 1 > k) { c = c->next; }
}
void e(struct node *h, int c2) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* false alarm: the second walk under an if */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  if (c2) { p = h; CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != 2) p = p->next; }
}
