// audit B2 probe gsl.c: an owning member of a structure GLOBAL (gs.q), given an interior value through an int ** alias (&gs.q), a loop, no free [split: gs_brk_wrong]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

struct buf gs = {NULL, 0};

// interior made in the body, then break (the loop names gs.q)
int gs_brk_wrong(void)
    CERASTES_REQUIRES(cerastes_owns(gs) && gs.q == NULL)
    CERASTES_ENSURES(r, cerastes_owns(gs))
{
  gs.q = (int *)malloc(sizeof(int));
  if (gs.q == NULL) {
    return -1;
  }
  *gs.q = 1;
  int **pp = &gs.q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = i;
    if (gs.q != NULL && i == 1) {
      (*pp)++;
      break;
    }
    i += 1;
  }
  return 0;
}
