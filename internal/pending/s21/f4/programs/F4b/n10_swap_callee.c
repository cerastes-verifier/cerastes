// n10_swap_callee.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

static void swap(struct buf *a, struct buf *b)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*b))
    CERASTES_ENSURES(a->data == cerastes_old(b->data))
    CERASTES_ENSURES(b->data == cerastes_old(a->data))
{
  int *t = a->data;
  a->data = b->data;
  b->data = t;
}

int f(void)
{
  struct buf w = { NULL, 0 };
  w.data = (int *)malloc(sizeof(int));
  if (w.data != NULL) {
    *w.data = 1;
  }
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    if (i == 0) {
      swap(&s, &w);
    }
    s.n = i;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  free(w.data);
  w.data = NULL;
  return r;
}
