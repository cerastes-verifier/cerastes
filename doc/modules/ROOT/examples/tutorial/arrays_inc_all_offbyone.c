// expect: error invariant-entry @ L26
// mode: c23, c++20
// The first invariant claims one element more than the loop has changed: at entry (n >= 1) a[0] is not yet one more than its entry value.
// Derived from arrays_inc_all.c.
// tag::source[]
#include <cerastes.h>

CERASTES_PURE bool small(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || (0 <= a[k] && a[k] < 100);
}
CERASTES_PURE bool added_one(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]) + 1;
}
CERASTES_PURE bool unchanged_from(int k, const int *a, int n, int i)
{
  return !(i <= k && k < n) || a[k] == cerastes_old(a[k]);
}

void inc_all(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 1 && cerastes_forall(small, a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(added_one, a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(added_one, a, i + 1)) // <- error
  CERASTES_INVARIANT(cerastes_forall(unchanged_from, a, n, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[i] = a[i] + 1;
    i = i + 1;
  }
}
// end::source[]
