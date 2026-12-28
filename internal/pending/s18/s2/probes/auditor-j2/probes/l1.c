#include "pre.h"
// a loop with a quantified invariant over members, a chain under a flag before, in, behind
int before_in_behind(struct node *o, struct node *n, int have, struct P *p, int m)
    LISTS
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    GIVES
    CERASTES_ENSURES(r, cerastes_owns_range(p, m) && cerastes_forall(x_zero, p, m))
{
  int v = have && n->next != NULL && n->next->value > 0;
  STEP;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = 0;
    i = i + 1;
  }
  v = have && n->next != NULL && n->next->value > 0;
  STEP;
  return v;
}
// the lists held by the loop, the chain read in it under a flag that the loop writes
int in_loop(struct node *o, struct node *n, int have, struct P *p, int m)
    LISTS
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    GIVES
    CERASTES_ENSURES(r, cerastes_owns_range(p, m) && cerastes_forall(x_zero, p, m))
{
  int v = 0;
  STEP;
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_INVARIANT((o == NULL || cerastes_owns_block(o)) && o != NULL)
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    v = have && n->next != NULL && n->next->value > 0;
    have = !have;
    STEP;
    p[i].x = 0;
    i = i + 1;
  }
  return v;
}
