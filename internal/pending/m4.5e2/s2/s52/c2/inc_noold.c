#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool small(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || (0 <= a[k] && a[k] < 100);
}
CERASTES_PURE bool upto(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || (1 <= a[k] && a[k] <= 100);
}
CERASTES_PURE bool from(int k, const int *a, int n, int i)
{
  return !(i <= k && k < n) || (0 <= a[k] && a[k] < 100);
}

void inc_all(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && cerastes_forall(small, a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(upto, a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(upto, a, i))
  CERASTES_INVARIANT(cerastes_forall(from, a, n, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[i] = a[i] + 1;
    i = i + 1;
  }
}
