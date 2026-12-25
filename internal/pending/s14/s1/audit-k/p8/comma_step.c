#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i;
  int j = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && j == i)
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++, j++) {
  }
  return j;
}
