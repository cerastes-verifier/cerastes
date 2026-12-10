// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 462 (the array insertion sort written for cerastes, the consumer of record 0065 Part D's tutorial and of the port that replaces VeriFast's insertion_sort.c) and record 0061 items 6 to 9: SORTEDNESS of an owned range (no permutation: that needs an array's values as a sequence: M8), by index loops with no pointer stepping: the outer loop's invariant is `cerastes_forall(sorted_at, a, i)` (the prefix is sorted); the inner loop sinks a[i] by swaps and carries the prefix of length i + 1 sorted except at the one pair (j - 1, j) (`sorted_but` with the free argument `j`) and the scalar fact `a[j - 1] <= a[j + 1]` that the swap's new pair (j, j + 1) needs; at its exit the guard gives the pair back and the invariant gives the prefix of length i + 1 sorted. Measures `n - i` and `j + 1`
// Pre-registered from question 462 and record 0061 item 9 (the idiom of forall_sorted_loop.c and forall_search.c), before any run in this file: verifies; UNSURE: the quantified inner invariant across the two writes of a swap (the framing of the quantifier's read classes through `a[j - 1] = ...; a[j] = ...`) and the arithmetic argument `i + 1` of the invariant's quantifier
// timeout: 900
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
    while (j > 0 && a[j - 1] > a[j]) {
      int t = a[j - 1];
      a[j - 1] = a[j];
      a[j] = t;
      j--;
    }
    i++;
  }
}
