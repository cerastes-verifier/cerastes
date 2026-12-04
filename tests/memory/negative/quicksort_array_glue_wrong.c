// expect: error postcondition @ L71
// mode: c23, c++20
// twin: tests/memory/quicksort_array.c
// Pins: question 462: the twin of quicksort_array.c with the right recursive call given the lower bound `lb` for the pivot `pv` (`quicksort(r, n - p - 1, lb, ub)`): the call's precondition still holds (the elements are in [lb, ub]) but its postcondition no longer says that the right part is at least the pivot, so the pair (p, p + 1) is not known ordered and quicksort's `sorted_at` postcondition fails at the closing brace of the function: one error, which proves that the proof that the three parts make `a` sorted is checked (not vacuous)
// Pre-registered from question 462, before any run in this file: one error, postcondition at quicksort's closing brace
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool sorted_at(int k, const int *a, int n)
{
  return !(0 <= k && k < n - 1) || a[k] <= a[k + 1];
}

CERASTES_PURE bool within(int k, const int *a, int n, int lb, int ub)
{
  return !(0 <= k && k < n) || (lb <= a[k] && a[k] <= ub);
}

CERASTES_PURE bool below(int k, const int *a, int n, int v)
{
  return !(0 <= k && k < n) || a[k] < v;
}

CERASTES_PURE bool atleast(int k, const int *a, int n, int v, int lo)
{
  return !(lo <= k && k < n) || v <= a[k];
}

CERASTES_PURE bool split_at(int k, const int *a, int n, int p)
{
  return (!(0 <= k && k < n && k < p) || a[k] < a[p]) && (!(0 <= k && k < n && k > p) || a[p] <= a[k]);
}

int partition(int *a, int n, [[maybe_unused]] int lb, [[maybe_unused]] int ub)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 1 && cerastes_forall(within, a, n, lb, ub))
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && 0 <= r && r < n && cerastes_forall(within, a, n, lb, ub) && cerastes_forall(split_at, a, n, r))
{
  int pv = a[n - 1];
  int i = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= i && i <= j && j <= n - 1 && cerastes_forall(within, a, n, lb, ub) && cerastes_forall(below, a, i, pv) && cerastes_forall(atleast, a, j, pv, i) && a[n - 1] == pv)
  CERASTES_DECREASES(n - 1 - j)
  while (j < n - 1) {
    if (a[j] < pv) {
      int t = a[i];
      a[i] = a[j];
      a[j] = t;
      i++;
    }
    j++;
  }
  int t = a[i];
  a[i] = a[n - 1];
  a[n - 1] = t;
  return i;
}

void quicksort(int *a, int n, int lb, int ub)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && cerastes_forall(within, a, n, lb, ub))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(sorted_at, a, n) && cerastes_forall(within, a, n, lb, ub))
    CERASTES_DECREASES(n)
{
  if (n <= 1) {
    return;
  }
  int p = partition(a, n, lb, ub);
  int pv = a[p];
  quicksort(a, p, lb, pv);
  int *r = a + p + 1;
  quicksort(r, n - p - 1, lb, ub);
}
