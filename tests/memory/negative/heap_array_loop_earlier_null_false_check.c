// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_earlier_null.c
// Pins: 0065 items 16, 17 and 19 (H1 audit issue 1): the twin of heap_array_loop_earlier_null.c with one added line after the loop, `CERASTES_CHECK(i == 0)`, which is false (`i == n` and `2 <= n` at the loop's exit): `check` at that line, one error, and nothing else (the loop is not vacuous: the guard's null test does not make the place's body or exit unreachable)
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probes d17 and d1-d5 (a false check after the loop is reported in the fixed shapes); one error at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *a = NULL;
  int *q = (int *)malloc(n * sizeof(int));
  if (q == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && a == NULL)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (a != NULL) {
      *a = 1;
    }
    q[i] = 1;
    i++;
  }
  CERASTES_CHECK(i == 0);  // <- here
  free(q);
  return 0;
}
