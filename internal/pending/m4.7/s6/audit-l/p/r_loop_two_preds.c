#include "base.h"
void k(int n)
    CERASTES_REQUIRES(0 <= n)
{
  struct node *p = nodes_nil();
  struct node *q = marks_nil();
  int i = 0;
  CERASTES_INVARIANT(nodes(p) && marks(q) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  CERASTES_UNFOLD(nodes(p));
  CERASTES_UNFOLD(marks(q));
}
