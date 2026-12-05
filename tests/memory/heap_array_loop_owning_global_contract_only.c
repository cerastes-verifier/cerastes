// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 16, 17 and 19 (H1 audit issue 1, FIXED by the audit's fix batch): a correct fill loop over an n-slot block beside an owning `int *` global in the function's contract: the owning global `g` is named by the contract only (`requires owns(g)`, `ensures owns(g)`), its value unknown at entry; the place guard of the loop's range place carries a null test on the other root (here the global's value), so the cells ride the invariant: verifies in both modes (the probe d4b/d4c had no read of `g` outside annotations, so the front end warned `set_but_not_used`, which `verified` and `error` tests may not carry: the first statement is `(void)(g == NULL);`, the one change from the probe) (program corrected once at the first run: `(void)g;` still drew warning #550-D in C++ mode, the read `(void)(g == NULL);` does not)
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe d4b_owning_global_contract_only.c (before the fix: `permission` at the store `p[i] = 1`); UNSURE: that the added `(void)(g == NULL);` (a read of the owning global under `owns(g)`) changes nothing: if it is reported, the read is the cause, not the loop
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
  free(p);
  return 0;
}
