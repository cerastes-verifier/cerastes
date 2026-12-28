#include "mk.h"
// do-while(0) and switch around the reads; quantified loop inside a branch under the flag
int once(int have, int k, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = 0;
  do {
    v = have && n->next->value > 0;
  } while (0);
  STEP;
  switch (k) {
  case 1: {
    v = have && n->next->value > 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))
    CERASTES_DECREASES(m - i)
    for (; i < m; i = i + 1) {
      p[i].x = 0;
    }
    CERASTES_CHECK(cerastes_forall(x_zero, p, m) && (!have || n->next->value == 5));
    break; }
  default:
    STEP;
  }
  STEP;
  DROP;
  return v;
}
int branch(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = 0;
  int i = 0;
  if (have) {
    STEP;
    CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))
    CERASTES_DECREASES(m - i)
    while (i < m) {
      p[i].x = 0;
      have = 0;
      i = i + 1;
    }
    v = have && n->next->value > 0;
    CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, p, m));
    STEP;
    have = 1;
  }
  DROP;
  return v;
}
