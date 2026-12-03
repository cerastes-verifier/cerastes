// audit B2 probe ml.c: an owning member reached through a pointer, given an interior value through an int ** alias, a loop, no free [split: hb_wrong]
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

// a heap structure: its member stepped through the alias, a loop, then handed to a destroyer
int hb_wrong(void)
{
  struct buf *b = (struct buf *)malloc(sizeof(struct buf));
  if (b == NULL) {
    return -1;
  }
  b->n = 0;
  b->q = (int *)malloc(sizeof(int));
  if (b->q == NULL) {
    free(b);
    return -1;
  }
  int **pp = &b->q;
  (*pp)++;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = i;
    i += 1;
  }
  buf_destroy(b);
  return 0;
}
