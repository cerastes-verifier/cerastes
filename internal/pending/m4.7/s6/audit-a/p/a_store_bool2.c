#include "pre.h"
struct box {
  int count;
  short small;
};
int t(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(r, cell(c))
{
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  b->count = cell_flag(c, i + 1);
  cell_set(c, i + 3);
  int z = b->count;
  free(b);
  return z;
}
