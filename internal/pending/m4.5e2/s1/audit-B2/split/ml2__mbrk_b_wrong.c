// audit B2 probe ml2.c: an owning member reached through a pointer parameter (p->q), contents initialized; the loop NAMES p->q (shape b) or carries a written invariant (shape d) [split: mbrk_b_wrong]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

// (b) interior made in the body, then break
void mbrk_b_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = i;
    if (p->q != NULL && i == 1) {
      (*pp)++;
      break;
    }
    i += 1;
  }
}
