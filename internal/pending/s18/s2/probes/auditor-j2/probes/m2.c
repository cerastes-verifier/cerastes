#include "mk.h"
// the loop reads the chain under the flag, and writes the flag: the loop must hold the nodes
int in(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m) && cerastes_forall(x_zero, p, m))
{
  MAKE;
  if (!have) { n->next = NULL; }
  int v = 0;
  int g = have;
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_INVARIANT((o == NULL || cerastes_owns_block(o)) && o != NULL)
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    v = g && n->next != NULL && n->next->value > 0;
    g = !g;
    STEP;
    p[i].x = 0;
    i = i + 1;
  }
  return v;
}
