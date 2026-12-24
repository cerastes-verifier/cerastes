#include "base.h"
void ext(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b));
void use(void)
{
  struct node *a = nodes_nil();
  ext(a, a);
  CERASTES_UNFOLD(nodes(a));
}
