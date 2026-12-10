// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 462 (option 1: a sortedness-only quicksort written for cerastes; VeriFast's quicksort.c also proves the permutation, which needs an array's values as a sequence: M8): `quicksort(a, n, lb, ub)` over an owned range whose every element lies in [lb, ub] sorts it (`cerastes_forall(sorted_at, a, n)`) and keeps the elements in [lb, ub]; the bounds are what the recursion needs without a permutation proof. `partition` (Lomuto, index loops, pivot `a[n - 1]`) returns the pivot's place `r` with every element below it less than the pivot and every element above it not less (`split_at`), the elements still within [lb, ub]. The recursion calls the left part `a[0..p)` with the bounds [lb, a[p]] and, through the pointer variable `r = a + p + 1`, the right part with [a[p], ub] (record 0065 Part C: a range based at an offset; the quantifier's argument stays the pointer itself, question 536). Measures: `n` for the recursion, `n - 1 - j` for partition's loop
// Pre-registered from question 462 and record 0061 item 9 (the idiom of forall_sorted_loop.c and forall_set_one_old.c), before any run in this file: verifies; UNSURE: `a[r]` as a quantifier's trailing argument in partition's ensures (the result as an index), the quantified facts over `r` against those over `a` after the two calls (the proof that the three parts make `a` sorted), and the time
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
  quicksort(r, n - p - 1, pv, ub);
}
