#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

int f(node *h, int k)
    CERASTES_REQUIRES(h == nullptr || cerastes_owns_block(h))
    CERASTES_ENSURES(h == nullptr || cerastes_owns_block(h))
{
  node *n = h;
  CERASTES_INVARIANT(n == nullptr || cerastes_owns_block(n))
  while (n != nullptr) {
    if (n->value == k) { break; }
    n = n->next;
  }
  bool found = n != nullptr;
  return found ? 1 : 0;
}
