#include "base.h"
void one(struct node *a)
    CERASTES_REQUIRES(nodes(a) && 5 <= INT_MAX - nodes_count(a))
    CERASTES_ENSURES(nodes(a))
{
  (void)a;
}
