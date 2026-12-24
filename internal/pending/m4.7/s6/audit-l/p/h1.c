#include "base.h"
void k(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) == 2)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  CERASTES_CHECK(nodes_count(m) == 2);
  struct node *old = *a;
  *a = NULL;
  CERASTES_FOLD(nodes(NULL));
  nodes_dispose(old);
  CERASTES_CHECK(nodes_count(m) == 2);
  CERASTES_CHECK(nodes_count(m) == 3); /*F check*/
}
