#include "base.h"
void k(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(*b))
{
  (void)a;
  (void)b;
}
