#include "base.h"
void swap2(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a))
    CERASTES_REQUIRES(cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b) && nodes(*b) && nodes(*a))
{
  struct node *t = *a;
  *a = *b;
  *b = t;
}
void keepsplit(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a))
    CERASTES_REQUIRES(nodes(b))
    CERASTES_ENSURES(nodes(b))
    CERASTES_ENSURES(nodes(a))
{
  (void)a;
  (void)b;
}
void use(void)
{
  struct node *x = NULL;
  struct node *y = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(y));
  swap2(&x, &y);
  struct node *p = x;
  struct node *q = y;
  keepsplit(p, q);
  nodes_dispose(p);
  nodes_dispose(q);
}
