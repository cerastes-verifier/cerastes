#include "base.h"
void k(struct node **a, struct node *m, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_old_value(nodes_count(m)) >= 0)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}

void k2(struct node **a, struct node *m, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_old_value(nodes_count(m)) > 5) /*F invariant*/
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}

void k3(struct node **a, struct node *m, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_old_value(nodes_count(m)) >= 0)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  CERASTES_CHECK(false); /*F check*/
}
