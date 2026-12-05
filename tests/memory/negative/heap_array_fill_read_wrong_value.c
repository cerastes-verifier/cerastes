// expect: error invariant-preserved @ L24
// mode: c23, c++20
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 items 16, 17 and 19 (the twin of heap_array_fill_read.c): the fill loop writes 101, which `small_at` (0 <= a[k] <= 100) refuses: the loop's quantified invariant over the n-slot block is not preserved: `invariant-preserved` at the invariant clause, one error (the second loop's entry then holds nothing to check: its invariant is assumed on the path that failed here)
// Pre-registered from record 0065 items 16 and 19, before any run; UNSURE: whether the second loop's entry row or the return's bound row add errors on the same path (the failed preservation ends the path in the existing forall_* twins)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool small_at(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || (0 <= a[k] && a[k] <= 100);
}

int fill_and_sum(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || (0 <= r && r <= 10000))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(small_at, p, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 101;
    i++;
  }
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n && 0 <= s && s <= 100 * j && cerastes_forall(small_at, p, n))
  CERASTES_DECREASES(n - j)
  while (j < n) {
    s += p[j];
    j++;
  }
  free(p);
  return s;
}
