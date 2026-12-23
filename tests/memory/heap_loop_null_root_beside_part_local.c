// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19b, the fourth site of table T-B (S11 Part B: the guard of a value place against a heap array part says `O != null ==> block_of(A) != block_of(O)`, O the pointer the part is taken from): `*x` of a local block written in a loop beside a local pointer to a structure with an array member that may still be null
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
  free(s);
  free(x);
}
