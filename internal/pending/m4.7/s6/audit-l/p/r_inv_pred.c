#include "base.h"
void k(struct node **a, struct node *m, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(m) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}
