#include "base.h"
void scan(struct node **a, struct node **b, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return;
    }
    i++;
  }
}

void scan_swap(struct node **a, struct node **b, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      struct node *t = *a;
      *a = *b;
      *b = t;
      return;
    }
    i++;
  }
}

void use(void)
{
  struct node *x = NULL;
  struct node *y = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(y));
  scan(&x, &y, 7);
  scan_swap(&y, &x, 7);
  nodes_dispose(x);
  nodes_dispose(y);
}
