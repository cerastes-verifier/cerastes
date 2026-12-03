// audit B2 probe ml2.c: an owning member reached through a pointer parameter (p->q), contents initialized; the loop NAMES p->q (shape b) or carries a written invariant (shape d) [split: mname_ok]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

// (b) by name: the loop steps p->q by name each iteration then back (correct), as the control for the alias forms
void mname_ok(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p->q != NULL) {
      a[i] = *p->q;
    }
    i += 1;
  }
}
