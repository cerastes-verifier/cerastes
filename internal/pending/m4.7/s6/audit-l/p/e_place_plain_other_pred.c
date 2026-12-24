#include "base.h"
void k(struct node **a, struct node *b)
    CERASTES_REQUIRES(nodes(b) && cerastes_owns(*a) && marks(*a))
    CERASTES_ENSURES(nodes(b) && cerastes_owns(*a) && marks(*a))
{
  (void)a;
  (void)b;
}
