#include "base.h"
void keep(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
}
typedef void two(struct node *a, struct node *b);
void use(void)
{
  two *f = keep;
  struct node *a = nodes_nil();
  f(a, a);
  CERASTES_UNFOLD(nodes(a));
}
