#include "base.h"
void k(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  struct node *t = *a;
  struct node *u = m;
  CERASTES_CHECK(nodes_count(t) >= 0);
  CERASTES_CHECK(nodes_count(u) >= 0);
  CERASTES_CHECK(nodes_count(m) >= 0);
}
