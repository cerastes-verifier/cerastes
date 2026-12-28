#include <cerastes.h>
int gi[2];
CERASTES_PURE bool small(int k, const int *p, int m) { return !(1 <= k && k < m) || p[k] <= 2147483647; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(small, gi, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
