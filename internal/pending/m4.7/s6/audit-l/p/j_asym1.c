#include "base.h"
void k(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  *a = NULL;
  *b = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));
}
void use(void)
{
  struct node *x = NULL;
  struct node *y = NULL;
  k(&x, &y);
  CERASTES_CHECK(false);
  nodes_dispose(x);
  nodes_dispose(y);
}
