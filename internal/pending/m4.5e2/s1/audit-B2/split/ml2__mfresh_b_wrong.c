// audit B2 probe ml2.c: an owning member reached through a pointer parameter (p->q), contents initialized; the loop NAMES p->q (shape b) or carries a written invariant (shape d) [split: mfresh_b_wrong]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

// (b) fresh malloc through the alias each iteration, the loop names p->q, no free
void mfresh_b_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int **pp = &p->q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pp = (int *)malloc(sizeof(int));
    if (p->q != NULL) {
      *p->q = 1;
    }
    a[i] = i;
    i += 1;
  }
}
