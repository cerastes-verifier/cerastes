#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

void f(node *&n)
    CERASTES_REQUIRES(n == nullptr || cerastes_owns_block(n))
    CERASTES_ENSURES(n == nullptr || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == nullptr || cerastes_owns_block(n))
  while (n != nullptr) {
    n = n->next;
  }
}
