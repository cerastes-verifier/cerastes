#include "base.h"
void k(struct node **a, struct node *b, struct node *c)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(b) && nodes(c))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(b) && nodes(c))
{
  (void)a;
  (void)b;
  (void)c;
}
