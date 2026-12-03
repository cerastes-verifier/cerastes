#include <cerastes.h>
CERASTES_PURE bool idx(int i, const int *a, int n)
{
  return i >= 0 || n > 0;
}
int f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 < n && n < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(idx, p + 1, n - 1))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return 0;
}
