#include "base.h"
void k(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*b))
{
  struct node *p = *a;
  struct node *q = *b;
  nodes_dispose(p);
  nodes_dispose(q);
}
void use(void)
{
  struct node *x = NULL;
  struct node *y = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(y));
  k(&x, &y);
}
