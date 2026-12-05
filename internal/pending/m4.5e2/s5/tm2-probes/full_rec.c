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

void merge_rec(int *a, int n, int m, int *tmp, int i, int j, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && 0 <= i && i <= m && m <= j && j <= n && k == i + (j - m) && cerastes_forall(sorted_at, a, m) && cerastes_forall(sorted_from, a, m, n) && cerastes_forall(sorted_at, tmp, k) && (k == 0 || i >= m || tmp[k - 1] <= a[i]) && (k == 0 || j >= n || tmp[k - 1] <= a[j]))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(sorted_at, tmp, n))
    CERASTES_DECREASES(n - k)
{
  if (k >= n) {
    return;
  }
  if (i < m && (j >= n || a[i] <= a[j])) {
    tmp[k] = a[i];
    merge_rec(a, n, m, tmp, i + 1, j, k + 1);
  } else {
    tmp[k] = a[j];
    merge_rec(a, n, m, tmp, i, j + 1, k + 1);
  }
}

void copy_rec(int *a, int n, int *tmp, int c)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && 0 <= c && c <= n && cerastes_forall(sorted_at, tmp, n) && cerastes_forall(sorted_at, a, c) && (c == 0 || a[c - 1] == tmp[c - 1]))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(sorted_at, a, n))
    CERASTES_DECREASES(n - c)
{
  if (c >= n) {
    return;
  }
  a[c] = tmp[c];
  copy_rec(a, n, tmp, c + 1);
}

void merge(int *a, int n, int m, int *tmp)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && 0 <= m && m <= n && cerastes_forall(sorted_at, a, m) && cerastes_forall(sorted_from, a, m, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(sorted_at, a, n))
{
  merge_rec(a, n, m, tmp, 0, m, 0);
  copy_rec(a, n, tmp, 0);
}

void mergesort(int *a, int n, int *tmp)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(sorted_at, a, n))
    CERASTES_DECREASES(n)
{
  if (n <= 1) {
    return;
  }
  int m = n / 2;
  mergesort(a, m, tmp);
  int *r = a + m;
  mergesort(r, n - m, tmp);
  merge(a, n, m, tmp);
}
