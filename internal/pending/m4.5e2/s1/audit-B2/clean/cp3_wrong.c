// audit B2 clean probe cp3_wrong.c: owning member p->q of a parameter, ensures owns(*p): the owner holds the interior pointer at entry and at every back edge (invariant *pp == in); the loop allocates and frees a scratch block (so the back-edge leak row and the offset-less place term are emitted); no free of the owner's block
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
  *pp = in;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && *pp == in)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pp = start;
    a[i] = *start;
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    *pp = in;
    i += 1;
  }
}
