#include "base.h"
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b && nodes_count(a) <= INT_MAX - nodes_count(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
}
