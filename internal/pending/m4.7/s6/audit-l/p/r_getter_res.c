#include "base.h"
struct node *k(struct node **a)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a))
    CERASTES_ENSURES(r, cerastes_owns(*a) && nodes(*a) && nodes(r) && nodes_count(r) == 0)
{
  struct node *r = *a;
  *a = NULL;
  CERASTES_FOLD(nodes(NULL));
  return r;
}
