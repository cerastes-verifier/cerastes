#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

void nodes_dispose(node *n)
    CERASTES_REQUIRES(n == nullptr || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == nullptr || cerastes_owns_block(n))
  while (n != nullptr) {
    node *next = n->next;
    free(n);
    n = next;
  }
}
int f(node *h, int k)
    CERASTES_REQUIRES(h == nullptr || cerastes_owns_block(h))
{
  node *n = h;
  CERASTES_INVARIANT(n == nullptr || cerastes_owns_block(n))
  while (n != nullptr) {
    if (n->value == k) { break; }
    n = n->next;
  }
  bool found = n != nullptr;
  nodes_dispose(h);
  return found ? 1 : 0;
}
