#include "pre.h"
// local array of structures; flag written by the loop; read in the loop under it, and in a check with a quantifier inside the loop body
int arr(struct node *o, struct node *n, int have)
    LISTS
    GIVES
{
  struct P v[3];
  int w = 0;
  STEP;
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_INVARIANT((o == NULL || cerastes_owns_block(o)) && o != NULL)
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_zero, v, i))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = 0;
    i = i + 1;
    CERASTES_CHECK(!have || n->next == NULL || cerastes_forall(x_or, v, i, n->next->value));
    STEP;
    have = 0;
  }
  w = have ? 1 : v[2].x;
  return w;
}
