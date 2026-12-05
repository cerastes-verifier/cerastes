// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_struct_part_maybe_null.c
// Pins: 0065 item 19 (H1 audit issue 1 and re-read H1r issue 1): the twin of heap_array_loop_struct_part_maybe_null.c with one added line after the loop, `CERASTES_CHECK(n < 0)`, which is false (`2 <= n`): `check` at that line, one error and nothing else (the permission and null facts of the loop are as in the positive)
// Pre-registered from audit H1r (build/m4.5e2/s5/auditor-report-H1r.md), before any run; probe n5b_struct_part_maybe_null_false.c (the audit: it fails with `check`); one error at the marked line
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
  CERASTES_CHECK(n < 0);  // <- here
  free(s);
  free(q);
  return 0;
}
