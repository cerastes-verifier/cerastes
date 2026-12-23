// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_beside_part_local.c
// Pins: 0065 item 19b, the fourth site of table T-B (S11 Part B: the guard of a value place against a heap array part says `O != null ==> block_of(A) != block_of(O)`, O the pointer the part is taken from): the loop writes `*x` (it ends at 2): the check that it still holds the value from before the loop is not provable
// Pre-registered from S11 session 1's il-analyst-b-report-1.md (the probe b_local_null.c) and record 0065 item 19b, before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf {
  int a[4];
};

void f(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return;
  }
  *x = 0;
  struct buf *s = NULL;
  if (c == 1) {
    s = (struct buf *)calloc(1, sizeof(struct buf));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  CERASTES_CHECK(*x == 0);  // <- here
  free(s);
  free(x);
}
