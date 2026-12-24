#include "base.h"
void k(struct node *a)
    CERASTES_REQUIRES(nodes(a) && nodes(a))
    CERASTES_ENSURES(nodes(a) && nodes(a))
{
  (void)a;
}
