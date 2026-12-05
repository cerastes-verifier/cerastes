// expect: verified
// expect: native-ok
// mode: c23, c++20
// A block of n ints from malloc(n * sizeof(int)): filled in a loop whose quantified invariant says which slots are written, summed, freed.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

CERASTES_PURE bool is_index(int k, const int *a, int m)
{
  return !(0 <= k && k < m) || a[k] == k;
}

int sum_of_indices(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || (0 <= r && r <= 10000))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_index, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = i;
    i = i + 1;
  }
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n && 0 <= s && s <= 100 * j && cerastes_forall(is_index, p, n))
  CERASTES_DECREASES(n - j)
  while (j < n) {
    s = s + p[j];
    j = j + 1;
  }
  free(p);
  return s;
}
// end::source[]
