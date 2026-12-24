#include "base.h"
void k(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes_count(m) == 0)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  (void)m;
  (void)a;
}
