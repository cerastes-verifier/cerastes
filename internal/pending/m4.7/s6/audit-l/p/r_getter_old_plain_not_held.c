#include "base.h"
void k(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && *a == m)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) == cerastes_old_value(nodes_count(m)))
{
  (void)a;
  (void)m;
}
