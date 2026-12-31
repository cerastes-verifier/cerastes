// w15_returned_block.c
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int *make(int k)
    CERASTES_REQUIRES(0 <= k && k <= 3)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    s.n = i;
    i = i + 1;
  }
  int *q = s.data;
  s.data = NULL;
  return q;
}
