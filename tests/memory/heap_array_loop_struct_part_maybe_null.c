// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19 (H1 audit issue 1 and re-read H1r issue 1, the changed branch `(h.whole || harrs[hj].whole)` with a non-whole partner): a correct fill loop over an n-slot `int` block `q` (nonnull on the loop's path) beside a heap STRUCTURE `s` (`struct box { int a[4]; }`, declared and allocated BEFORE `q`) whose array part is touched in the loop under `if (s != NULL)` and whose pointer may be null (`malloc` of the structure is not tested): the heap array's range place carries the partner's null test (`(s != null) ==> ...`), so both blocks ride the invariant and the program verifies in both modes (and `free(s)` and `free(q)` follow the loop)
// Pre-registered from audit H1r (build/m4.5e2/s5/auditor-report-H1r.md), before any run; probe n5_struct_part_maybe_null.c (the audit's lint of the emitted Viper found 7 problems on it before the fix of the re-read; the fix's test is this one); UNSURE: none beyond the probe
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct box { int a[4]; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct box *s = (struct box *)malloc(sizeof(struct box));
  int *q = (int *)malloc(n * sizeof(int));
  if (q == NULL) {
    free(s);
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (s != NULL) {
      s->a[0] = 2;
    }
    q[i] = 1;
    i++;
  }
  free(s);
  free(q);
  return 0;
}
