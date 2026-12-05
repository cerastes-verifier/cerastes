// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the control of the pair: its other order (the structure allocated first) has the must-fail twin negative/heap_array_loop_struct_part_maybe_null_false_check.c; the same false `check` after this order would fail the same way, and the branch this order exercises (a structure part later than the range place) is the one the emitted Viper lints clean before the fix
// Pins: 0065 item 19 (H1 audit issue 1 and re-read H1r issue 1): the other declaration order of heap_array_loop_struct_part_maybe_null.c: the n-slot block `q` is allocated and tested for null FIRST, the heap structure `s` (maybe null, its array part touched in the loop under `if (s != NULL)`) after it, so the structure's array part is the later one; the program verifies in both modes (the emitted Viper lints clean before and after the fix of the re-read: this order is the control of the pair)
// Pre-registered from audit H1r (build/m4.5e2/s5/auditor-report-H1r.md), before any run; probe n5c_struct_part_after.c; UNSURE: none beyond the probe
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct box { int a[4]; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *q = (int *)malloc(n * sizeof(int));
  if (q == NULL) {
    return -1;
  }
  struct box *s = (struct box *)malloc(sizeof(struct box));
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
