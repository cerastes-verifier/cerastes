// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_owning_global_contract_only.c
// Pins: 0065 items 16, 17 and 19 (H1 audit issue 1): the twin of heap_array_loop_owning_global_contract_only.c with one added line after the loop, `CERASTES_CHECK(i == 0)`, which is false (`i == n` and `2 <= n`): `check` at that line, one error (the positive's `(void)(g == NULL);` is kept) (program corrected once at the first run: `(void)g;` still drew warning #550-D in C++ mode, the read `(void)(g == NULL);` does not)
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe d4b_owning_global_contract_only.c plus the false check; one error at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING static int *g = NULL;

int f(int n)
    CERASTES_REQUIRES(cerastes_owns(g) && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns(g) && (r == 0 || r == -1))
{
  (void)(g == NULL);
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 1;
    i++;
  }
  CERASTES_CHECK(i == 0);  // <- here
  free(p);
  return 0;
}
