#include "base.h"
void k(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a))
    CERASTES_DECREASES(nodes_count(m))
{
  CERASTES_UNFOLD(nodes(m));
  if (m != NULL) {
    struct node *rest = m->next;
    free(m);
    k(a, rest);
  }
}

void k2(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a))
    CERASTES_DECREASES(nodes_count(m))
{
  k2(a, m); /*F termination*/
}

void k3(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_DECREASES(nodes_count(*a))
{
  k3(b, a); /*F termination*/
}
