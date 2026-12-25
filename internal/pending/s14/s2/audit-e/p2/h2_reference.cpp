#include <cerastes.h>
#include <cstdlib>

struct node {
  CERASTES_OWNING node *next;
  int value;
};

void f(node *&h)
    CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h))
    CERASTES_ENSURES(h != nullptr && cerastes_owns_block(h))
{
}
