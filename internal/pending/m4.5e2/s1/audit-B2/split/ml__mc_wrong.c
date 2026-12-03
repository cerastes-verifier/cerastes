// audit B2 probe ml.c: an owning member reached through a pointer, given an interior value through an int ** alias, a loop, no free [split: mc_wrong]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

void buf_destroy(struct buf *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  if (p != NULL) {
    free(p->q);
    free(p);
  }
}

// (c) the loop reaches p->q's cell only through *pp; interior made in the body
void mc_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  int **pp = &p->q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 0) {
      (*pp)++;
    }
    a[i] = i;
    i += 1;
  }
}
