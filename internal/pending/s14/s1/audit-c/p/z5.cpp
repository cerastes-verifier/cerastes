#include <cerastes.h>
#include <stdlib.h>
#define OWN(p) (p == nullptr || cerastes_owns_block(p))
struct node { CERASTES_OWNING node *next; int value; };
void a(node *h) CERASTES_REQUIRES(h != nullptr && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != nullptr)
  while (node *x = c->next) { c = x; }
}
