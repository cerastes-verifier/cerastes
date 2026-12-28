#include "mk.h"
int arr(int have)
{
  MAKE;
  struct P v[3] = {{0, 1}, {0, 2}, {0, 3}};
  CERASTES_CHECK(cerastes_forall(x_or, v, 3, have));
  STEP;
  CERASTES_CHECK((!have || n->next->value <= 2147483647) && cerastes_forall(x_zero, v, 3));
  STEP;
  CERASTES_CHECK(cerastes_forall(x_zero, v, 3) && (!have || n->next->value <= 2147483647));
  STEP;
  int i = 0;
  int w = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_zero, v, 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].y = 7;
    i = i + 1;
  }
  w = have ? n->next->value : v[2].x;
  STEP;
  DROP;
  return w;
}
