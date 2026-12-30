// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_struct_part_maybe_null_order.c
// Pins: 0065 item 19: the other declaration order of the twin of heap_array_loop_struct_part_maybe_null.c: the branch that
// this order exercises (a structure part later than the range place) states nothing false
// Pre-registered before any run (M4.8 session 1, pairs): 1 error, `check` at the marked line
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
  CERASTES_CHECK(n < 0);  // <- here
  free(s);
  free(q);
  return 0;
}
