#include <cerastes.h>
#include <stdlib.h>
#define OWN(p) (p == nullptr || cerastes_owns_block(p))
struct node { CERASTES_OWNING node *next; int value; };
void b(node *h) CERASTES_REQUIRES(h != nullptr && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != nullptr)
  for (; c->next; c = c->next) { int &v = c->value; v = 3; }
}
void d(node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) // F null
{
  node *c = h;
  CERASTES_INVARIANT(OWN(c))
  for (; c->next; c = c->next) { int &v = c->value; v = 3; }
}
