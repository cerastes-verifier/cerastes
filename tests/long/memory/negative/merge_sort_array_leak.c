// expect: error leak @ L52
// mode: c23, c++20
// twin: tests/long/memory/merge_sort_array.c
// Pins: question 462 and record 0065 item 17 (the leak twin of the merge sort, cut down by question 285: the full file's leak run took over 300 s in c23): `merge` alone, `merge_rec` and `copy_rec` declared with their contracts and no bodies (so their `requires` and `ensures` are the same as in tests/long/memory/merge_sort_array.c), returns without `free(tmp)`: the n-slot temporary is still held at the closing brace: `leak`, one error // Pre-registered from record 0065 items 17 and 19 and question 462, before any run
// timeout: 900
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool sorted_at(int k, const int *a, int n)
{
  return !(0 <= k && k < n - 1) || a[k] <= a[k + 1];
}

CERASTES_PURE bool sorted_from(int k, const int *a, int lo, int n)
{
  return !(lo <= k && k < n - 1) || a[k] <= a[k + 1];
}

CERASTES_PURE bool zero_at(int k, const int *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}
void merge_rec(int *a, int n, int m, int *tmp, int i, int j, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && 0 <= i && i <= m && m <= j && j <= n && k == i + (j - m) && cerastes_forall(sorted_at, a, m) && cerastes_forall(sorted_from, a, m, n) && cerastes_forall(sorted_at, tmp, k) && (k == 0 || i >= m || tmp[k - 1] <= a[i]) && (k == 0 || j >= n || tmp[k - 1] <= a[j]))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(sorted_at, tmp, n))
    CERASTES_DECREASES(n - k);

void copy_rec(int *a, int n, int *tmp, int c)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && 0 <= c && c <= n && cerastes_forall(sorted_at, tmp, n) && cerastes_forall(sorted_at, a, c) && (c == 0 || a[c - 1] == tmp[c - 1]))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(sorted_at, a, n))
    CERASTES_DECREASES(n - c);

void merge(int *a, int n, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 0 <= m && m <= n && cerastes_forall(sorted_at, a, m) && cerastes_forall(sorted_from, a, m, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(sorted_at, a, n))
{
  int *tmp = (int *)malloc(n * sizeof(int));
  if (tmp == NULL) {
    abort();
  }
  int z = 0;
  CERASTES_INVARIANT(0 <= z && z <= n && cerastes_forall(zero_at, tmp, z) && cerastes_forall(sorted_at, a, m) && cerastes_forall(sorted_from, a, m, n))
  CERASTES_DECREASES(n - z)
  while (z < n) {
    tmp[z] = 0;
    z = z + 1;
  }
  merge_rec(a, n, m, tmp, 0, m, 0);
  copy_rec(a, n, tmp, 0);

}

