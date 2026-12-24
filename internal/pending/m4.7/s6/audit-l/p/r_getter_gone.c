#include "base.h"
void k(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes_count(m) == 0)
{
  nodes_dispose(m);
}
