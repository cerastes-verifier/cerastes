// mode: c23, c++20
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool sorted_at(int k, const int *a, int n)
{
  return !(0 <= k && k < n - 1) || a[k] <= a[k + 1];
}

CERASTES_PURE bool sorted_from(int k, const int *a, int lo, int n)
{
  return !(lo <= k && k < n - 1) || a[k] <= a[k + 1];
}

CERASTES_PURE bool sorted_two(int k, const int *a, int m, int n)
{
  return !(0 <= k && k < n - 1 && k + 1 != m) || a[k] <= a[k + 1];
}

CERASTES_PURE bool same_at(int k, const int *a, int n, const int *b)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool mixed_at(int k, const int *a, int c, const int *tmp)
{
  return !(0 <= k && k < c - 1) || tmp[k] <= a[k + 1];
}

void derive(int *a, int n, int *tmp)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(mixed_at, a, n, tmp) && cerastes_forall(same_at, a, n, tmp))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(sorted_at, a, n))
{
}
