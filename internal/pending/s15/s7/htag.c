// right: verified (control, H object, tag member)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct rec { const int tag[2]; long n; };
struct node { struct rec *r; };
struct rec *curr(struct node *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->r) && h->r->tag[1] == 1)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && r->tag[1] == 1)
{
  return h->r;
}
void f(struct node *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->r) && h->r->tag[1] == 1)
{
  struct rec *c = curr(h);
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    c->n = 1;
    i++;
  }
  CERASTES_CHECK(c->tag[1] == 1);
}
