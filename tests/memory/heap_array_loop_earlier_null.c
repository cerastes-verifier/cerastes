// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 16, 17 and 19 (H1 audit issue 1, FIXED by the audit's fix batch): a heap-array loop beside an EARLIER pointer that is null at the loop's entry (`int *a = NULL;` before the `malloc`), the loop using both pointers (`*a` under `a != NULL`, `q[i]`): the place guard of the block's range place carries a null test on the other root (without it `block_of(null)` is unconstrained, the guard is unprovable, the place is off, the body has no permission for `q[i]`): verifies in both modes
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe d17_earlier_null_pointer.c (before the fix: `permission` at the store `q[i] = 1`, `writes q[i] without owning it`); UNSURE: none beyond the fix landing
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
  free(q);
  return 0;
}
