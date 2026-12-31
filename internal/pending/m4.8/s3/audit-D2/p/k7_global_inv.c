#include <cerastes.h>
int g;
int f3(int *p, int n) CERASTES_REQUIRES(1 <= n && n <= 9 && cerastes_owns(g) && cerastes_owns_range(p, n) && p[0] == 5) CERASTES_ENSURES(r, r == 5)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && p[0] == 5)
  CERASTES_DECREASES(n - i)
  while (i < n) { g = 1; i = i + 1; }
  return p[0];
}
