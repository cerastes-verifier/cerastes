#include "pre.h"
struct box {
  int count;
  short small;
};
void t(struct cell *c, struct box *b, int i)
    CERASTES_REQUIRES(cell(c) && cerastes_owns(*b) && 0 <= i && i < 10)
    CERASTES_ENSURES(cell(c) && cerastes_owns(*b))
{
  b->count = cell_put(c, i + 1);
  b->small = cell_put(c, i + 2);
}
