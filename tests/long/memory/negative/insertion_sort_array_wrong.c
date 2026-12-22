// expect: error invariant-preserved @ L24
// mode: c23, c++20
// timeout: 900
// twin: tests/long/memory/insertion_sort_array.c
// Pins: question 462: the twin of insertion_sort_array.c with the inner loop's guard `j > 1` for `j > 0` (an off-by-one): the sinking stops with the key at index 1 and a[0] > a[1] possible, so the prefix of length i + 1 is not sorted at the end of the outer body: the OUTER invariant is not preserved (one error, at the outer invariant); the inner invariant still holds (the guard only stops earlier) and the loops still terminate
// Pre-registered from question 462 and the twin's reading of the inner invariant, before any run in this file: one error, invariant-preserved at the outer loop's invariant; UNSURE: that the report names the outer invariant and not the ensures or the inner invariant Moved to tests/long/ in M4.6 session 11 (record 0057, question 682(a): timed out at the 300 s limit on two Ubuntu jobs of the nightly 50848546754 and once before; the added timeout line moved the code down, so the blank line after the includes was removed and the expect line stays)
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool sorted_at(int k, const int *a, int n)
{
  return !(0 <= k && k < n - 1) || a[k] <= a[k + 1];
}

CERASTES_PURE bool sorted_but(int k, const int *a, int n, int j)
{
  return !(0 <= k && k < n - 1 && k + 1 != j) || a[k] <= a[k + 1];
}

void insertion_sort(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(sorted_at, a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(sorted_at, a, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = i;
    CERASTES_INVARIANT(0 <= j && j <= i && i < n && cerastes_forall(sorted_but, a, i + 1, j) && (j == 0 || j == i || a[j - 1] <= a[j + 1]))
    CERASTES_DECREASES(j + 1)
    while (j > 1 && a[j - 1] > a[j]) {
      int t = a[j - 1];
      a[j - 1] = a[j];
      a[j] = t;
      j--;
    }
    i++;
  }
}
