#include "base.h"
void k(struct node **a, struct node **b, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(*b) == 0)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  (void)m;
  (void)a;
  (void)b;
}
