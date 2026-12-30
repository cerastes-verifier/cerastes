// a18_param_dropped.c
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

void refill(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct buf u = { NULL, 0 };
    u.data = (int *)malloc(sizeof(int));
    u.n = i;
    free(u.data);
    u.data = NULL;
    if (i == 1) {
      free(b->data);
      b->data = NULL;
    }
    i = i + 1;
  }
}
