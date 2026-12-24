#include "base.h"
void k(struct node **a)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a))
{
  struct node *t = *a;
  CERASTES_CHECK(nodes_count(t) >= 0);
}
