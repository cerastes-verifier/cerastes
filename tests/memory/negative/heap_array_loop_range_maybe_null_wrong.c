// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_range_maybe_null.c
// Pins: 0065 item 19, "Amended by S11", 19c (residual 3): twin of heap_array_loop_range_maybe_null.c: after the loop `i == n`, so `i == n + 1` is false: `check`, one error (the state after the loop is not contradictory)
// Pre-registered from S11 table T-C (build/s11/s1/tc-report.md), before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int *a, int m, int n)
    CERASTES_REQUIRES(0 <= m && m <= 100 && 1 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, m)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_range(a, m)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 1;
    if (a != NULL && i < m) {
      a[i] = 2;
    }
    i++;
  }
  CERASTES_CHECK(i == n + 1);  // <- here
  free(p);
  return 0;
}
