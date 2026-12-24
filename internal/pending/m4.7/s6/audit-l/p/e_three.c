#include "base.h"
void keep3(struct node *a, struct node *b, struct node *c)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && nodes(c))
    CERASTES_ENSURES(nodes(a) && nodes(b) && nodes(c))
{
  (void)a;
  (void)b;
  (void)c;
}
void keep21(struct node *a, struct node *b, struct node *c)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && marks(c))
    CERASTES_ENSURES(nodes(a) && nodes(b) && marks(c))
{
  (void)a;
  (void)b;
  (void)c;
}
void loop2_contract1(struct node *a, int k)
    CERASTES_REQUIRES(nodes(a) && 0 <= k)
    CERASTES_ENSURES(nodes(a))
{
  struct node *p = nodes_nil();
  struct node *q = nodes_nil();
  int i = 0;
  CERASTES_INVARIANT(nodes(p) && nodes(q) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
  CERASTES_UNFOLD(nodes(p));
  CERASTES_UNFOLD(nodes(q));
}
