// audit B2 clean probe cp_null_ok.c: owning member p->q of a parameter, handed back by ensures owns(*p): twin: the loop stores NULL through the alias; the block is freed through the holder after the loop (correct)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

CERASTES_OWNING static int *g = NULL;

void f(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  int *start = *pp;
  int *in = start + 1;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = *start;
    *pp = NULL;
    i += 1;
  }
  free(start);
}
