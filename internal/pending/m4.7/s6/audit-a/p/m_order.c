#include "pre.h"
struct pos { int v; };
int t(struct cell *c, int i, struct pos *p)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(r, cell(c))
{
  int x = 0;
  int a = cell_put(c, i + 1), b = cell_put(c, a + 1);
  x = cell_put(c, x + p->v);
  x = cell_put(c, x + p->v + a + b);
  return cell_put(c, x - p->v);
}
